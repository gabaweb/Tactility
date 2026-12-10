// SPDX-License-Identifier: Apache-2.0

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "adc.h"

#include <tactility/freertos/freertos.h>
#include <tactility/error.h>

struct Device;

/**
 * @brief API for ADC controller drivers.
 */
struct AdcControllerApi {
    /**
     * @brief Reads the raw conversion result of an ADC channel.
     * @param[in] device the ADC controller device
     * @param[in] channel the channel index to read
     * @param[out] out_raw the raw conversion result
     * @param[in] timeout the maximum time to wait for the operation to complete
     * @retval ERROR_NONE when the read operation was successful
     * @retval ERROR_OUT_OF_RANGE when the channel index is not configured
     * @retval ERROR_TIMEOUT when the operation timed out
     */
    error_t (*read_raw)(struct Device* device, uint8_t channel, int* out_raw, TickType_t timeout);
    /** Optional calibrated read. Returns ERROR_NOT_SUPPORTED if calibration is unavailable. */
    error_t (*read_millivolts)(struct Device* device, uint8_t channel, int* out_mv, TickType_t timeout);
};

/**
 * @brief Reads the raw conversion result of an ADC channel using the specified controller.
 * @param[in] device the ADC controller device
 * @param[in] channel the channel index to read
 * @param[out] out_raw the raw conversion result
 * @param[in] timeout the maximum time to wait for the operation to complete
 * @retval ERROR_NONE when the read operation was successful
 */
error_t adc_controller_read_raw(struct Device* device, uint8_t channel, int* out_raw, TickType_t timeout);

/**
 * @brief Reads the raw conversion result of the ADC channel described by the given spec.
 * @param[in] spec the channel spec, as acquired from a devicetree phandle reference (e.g. `<&adc0 3>`)
 * @param[out] out_raw the raw conversion result
 * @param[in] timeout the maximum time to wait for the operation to complete
 * @retval ERROR_NONE when the read operation was successful
 */
error_t adc_channel_read_raw(const struct AdcChannelSpec* spec, int* out_raw, TickType_t timeout);

/**
 * @brief Reads the calibrated voltage, in millivolts, of the specified ADC channel.
 * @retval ERROR_NOT_SUPPORTED when the controller cannot provide a calibrated reading
 */
error_t adc_channel_read_millivolts(const struct AdcChannelSpec* spec, int* out_mv, TickType_t timeout);

extern const struct DeviceType ADC_CONTROLLER_TYPE;

#ifdef __cplusplus
}
#endif
