IOTBUFFER_VERSION = 1.0
IOTBUFFER_SITE = $(BR2_EXTERNAL_project_base_PATH)/package/iotbuffer
IOTBUFFER_SITE_METHOD = local
# IOTBUFFER_GIT_SUBMODULES = YES

# IOTBUFFER_MODULE_SUBDIRS = aesd-char-driver
# define IOTBUFFER_INSTALL_TARGET_CMDS
# 	$(INSTALL) -m 0755 $(@D)/aesd-char-driver/aesdchar_load   $(TARGET_DIR)/usr/bin/aesdchar_load
# 	$(INSTALL) -m 0755 $(@D)/aesd-char-driver/aesdchar_unload $(TARGET_DIR)/usr/bin/aesdchar_unload
# endef

$(eval $(kernel-module))
$(eval $(generic-package))