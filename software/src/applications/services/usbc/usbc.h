#pragma once

#include <stdbool.h>
#include <stdint.h>

#include <usb_pd.h>
#include <usb_pd_platform.h>

#include <applications/services/usbc/usbc_port.h>

#ifdef __cplusplus
extern "C" {
#endif

#define RECORD_USBC "usbc"

typedef enum {
    UsbcTcpp03PowerModeUnknown,
    UsbcTcpp03PowerModeOff,
    UsbcTcpp03PowerModeHibernate,
    UsbcTcpp03PowerModeLowPower,
    UsbcTcpp03PowerModeNormal,
} UsbcTcpp03PowerMode;

typedef struct {
    UsbcTcpp03PowerMode power_mode;
    bool provider_switch_closed;
    bool vbus_discharge_enabled;
} UsbcTcpp03State;

typedef struct {
    UsbPdPortMode mode;
    bool attached;
    bool partner_not_pd;
    UsbPdPowerRole power_role;
    UsbPdDataRole data_role;
    UsbPdCcPin cc_pin;
    UsbPdRpCurrent rp_current;
    UsbPdSpecRevision spec_revision;
    bool spec_revision_negotiated;
    UsbPdVbusLevel vbus_level;
    UsbPdContract contract;
    UsbPdCapabilities partner_source_capabilities;
    UsbPdCapabilities partner_sink_capabilities;
    UsbPdCapabilities offer;
    bool tcpp03_faulted;
    UsbcTcpp03State tcpp03;
} UsbcPortStatus;

typedef struct {
    UsbcPortStatus ports[UsbcPortCount];
} UsbcStatus;

typedef struct Usbc Usbc;

void usbc_get_status(Usbc* usbc, UsbcStatus* status);

void usbc_request_temporary_usb_bypass(Usbc* usbc);

int32_t usbc_srv(void* context);

#ifdef __cplusplus
}
#endif
