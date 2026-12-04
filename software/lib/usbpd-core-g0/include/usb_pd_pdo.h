#ifndef USB_PD_PDO_H_
#define USB_PD_PDO_H_

#include "usb_pd_types.h"

typedef enum {
    UsbPdFastRoleSwapCurrentNone,
    UsbPdFastRoleSwapCurrentDefault,
    UsbPdFastRoleSwapCurrent1A5,
    UsbPdFastRoleSwapCurrent3A0,
} UsbPdFastRoleSwapCurrent;

UsbPdPdoType usb_pd_pdo_get_type(uint32_t pdo);
uint32_t usb_pd_pdo_make_fixed(uint32_t voltage_mv, uint32_t current_ma);
bool usb_pd_pdo_is_pps(uint32_t pdo);
uint32_t usb_pd_pdo_get_max_voltage_mv(uint32_t pdo);
uint32_t usb_pd_pdo_get_min_voltage_mv(uint32_t pdo);
uint32_t usb_pd_pdo_get_max_current_ma(uint32_t pdo);
uint32_t usb_pd_pdo_set_max_current_ma(uint32_t pdo, uint32_t current_ma);
bool usb_pd_pdo_is_dual_role_power(uint32_t pdo);
bool usb_pd_pdo_is_usb_suspend_supported(uint32_t pdo);
bool usb_pd_pdo_is_unconstrained_power(uint32_t pdo);
bool usb_pd_pdo_is_usb_communications_capable(uint32_t pdo);
bool usb_pd_pdo_is_dual_role_data(uint32_t pdo);
uint32_t usb_pd_pdo_set_dual_role_power(uint32_t pdo, bool dual_role_power);
uint32_t usb_pd_pdo_set_higher_capability(uint32_t sink_pdo, bool higher_capability);
uint32_t usb_pd_pdo_set_unconstrained_power(uint32_t pdo, bool unconstrained_power);
uint32_t usb_pd_pdo_set_usb_communications_capable(uint32_t pdo, bool usb_communications_capable);
uint32_t usb_pd_pdo_set_dual_role_data(uint32_t pdo, bool dual_role_data);
UsbPdFastRoleSwapCurrent usb_pd_pdo_get_fast_role_swap_current(uint32_t sink_pdo);
uint32_t
    usb_pd_pdo_set_fast_role_swap_current(uint32_t sink_pdo, UsbPdFastRoleSwapCurrent current);

uint8_t usb_pd_rdo_get_object_position(uint32_t rdo);
uint32_t usb_pd_rdo_get_operating_current_ma(uint32_t rdo, uint32_t pdo);
uint32_t usb_pd_rdo_get_pps_voltage_mv(uint32_t rdo);
uint32_t usb_pd_rdo_make(
    uint8_t object_position,
    uint32_t pdo,
    uint32_t current_ma,
    uint32_t pps_voltage_mv);
bool usb_pd_rdo_is_capability_mismatch(uint32_t rdo);
uint32_t usb_pd_rdo_set_capability_mismatch(uint32_t rdo, bool capability_mismatch);
uint32_t usb_pd_rdo_set_usb_communications_capable(uint32_t rdo, bool usb_communications_capable);
uint32_t usb_pd_rdo_set_no_usb_suspend(uint32_t rdo, bool no_usb_suspend);

#endif
