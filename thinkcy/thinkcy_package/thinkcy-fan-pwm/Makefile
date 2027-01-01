include $(TOPDIR)/rules.mk

PKG_NAME:=thinkcy-fan-pwm
PKG_VERSION:=1.0
PKG_RELEASE:=1

include $(INCLUDE_DIR)/package.mk

define Package/thinkcy-fan-pwm
  SECTION:=utils
  CATEGORY:=Utilities
  TITLE:=Software PWM fan control via GPIO
endef

define Package/thinkcy-fan-pwm/description
  Lightweight C utility to drive a cooling fan using software PWM on a GPIO pin.
endef

define Build/Prepare
	mkdir -p $(PKG_BUILD_DIR)
	$(CP) ./src/* $(PKG_BUILD_DIR)/
endef

define Build/Compile
	$(TARGET_CC) $(TARGET_CFLAGS) -o $(PKG_BUILD_DIR)/fan_pwm $(PKG_BUILD_DIR)/fan_pwm.c
endef

define Package/thinkcy-fan-pwm/install
	$(INSTALL_DIR) $(1)/usr/bin
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/fan_pwm $(1)/usr/bin/fan_pwm
endef

$(eval $(call BuildPackage,thinkcy-fan-pwm))
