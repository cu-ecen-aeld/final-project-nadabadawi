GATEWAY_VERSION = 1.0
GATEWAY_SITE = $(BR2_EXTERNAL_project_base_PATH)/package/gateway/src
GATEWAY_SITE_METHOD = local

GATEWAY_DEPENDENCIES = libcurl sqlite mosquitto json-for-modern-cpp

define GATEWAY_BUILD_CMDS
    $(MAKE) -C $(@D) \
        CXX="$(TARGET_CXX)" \
        CC="$(TARGET_CC)"
endef

define GATEWAY_INSTALL_TARGET_CMDS
    $(INSTALL) -D -m 0755 $(@D)/gateway \
        $(TARGET_DIR)/usr/bin/gateway
endef

$(eval $(generic-package))