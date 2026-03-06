#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/mutex.h>
#include <linux/wait.h>
#include <linux/uaccess.h>

#define DEVICE_NAME "iot_buffer"
#define CLASS_NAME  "iot"

#define BUFFER_SIZE 4096
#define IOTBUFFER_IOC_CLEAR _IO('i', 1)

static dev_t dev_number;
static struct cdev iot_cdev;
static struct class *iot_class;

static char buffer[BUFFER_SIZE];
static size_t read_pos = 0;
static size_t write_pos = 0;
static size_t data_size = 0;

static DEFINE_MUTEX(buffer_mutex);
static DECLARE_WAIT_QUEUE_HEAD(read_queue);
static DECLARE_WAIT_QUEUE_HEAD(write_queue);

static int iot_open(struct inode *inode, struct file *file)
{
    return 0;
}

static int iot_release(struct inode *inode, struct file *file)
{
    return 0;
}

static ssize_t iot_read(struct file *file, char __user *buf,
                        size_t len, loff_t *offset)
{
    if (wait_event_interruptible(read_queue, data_size > 0))
        return -ERESTARTSYS;

    mutex_lock(&buffer_mutex);

    if (len > data_size)
        len = data_size;

    if (copy_to_user(buf, buffer + read_pos, len)) {
        mutex_unlock(&buffer_mutex);
        return -EFAULT;
    }

    read_pos = (read_pos + len) % BUFFER_SIZE;
    data_size -= len;

    mutex_unlock(&buffer_mutex);
    wake_up_interruptible(&write_queue);

    return len;
}

static ssize_t iot_write(struct file *file,
                         const char __user *buf,
                         size_t len, loff_t *offset)
{
    if (wait_event_interruptible(write_queue, data_size < BUFFER_SIZE))
        return -ERESTARTSYS;

    mutex_lock(&buffer_mutex);

    if (len > BUFFER_SIZE - data_size)
        len = BUFFER_SIZE - data_size;

    if (copy_from_user(buffer + write_pos, buf, len)) {
        mutex_unlock(&buffer_mutex);
        return -EFAULT;
    }

    write_pos = (write_pos + len) % BUFFER_SIZE;
    data_size += len;

    mutex_unlock(&buffer_mutex);
    wake_up_interruptible(&read_queue);

    return len;
}

static long iot_ioctl(struct file *file,
                      unsigned int cmd,
                      unsigned long arg)
{
    if (cmd == IOTBUFFER_IOC_CLEAR) {
        mutex_lock(&buffer_mutex);
        read_pos = 0;
        write_pos = 0;
        data_size = 0;
        mutex_unlock(&buffer_mutex);
        return 0;
    }

    return -EINVAL;
}

static struct file_operations fops = {
    .owner = THIS_MODULE,
    .open = iot_open,
    .release = iot_release,
    .read = iot_read,
    .write = iot_write,
    .unlocked_ioctl = iot_ioctl,
};

static int __init iot_init(void)
{
    alloc_chrdev_region(&dev_number, 0, 1, DEVICE_NAME);

    cdev_init(&iot_cdev, &fops);
    cdev_add(&iot_cdev, dev_number, 1);

    iot_class = class_create(THIS_MODULE, CLASS_NAME);
    device_create(iot_class, NULL, dev_number, NULL, DEVICE_NAME);

    return 0;
}

static void __exit iot_exit(void)
{
    device_destroy(iot_class, dev_number);
    class_destroy(iot_class);
    cdev_del(&iot_cdev);
    unregister_chrdev_region(dev_number, 1);
}

module_init(iot_init);
module_exit(iot_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("IoT Gateway Circular Buffer Driver");