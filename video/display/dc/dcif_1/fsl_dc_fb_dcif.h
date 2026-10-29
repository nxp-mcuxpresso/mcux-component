/*
 * Copyright 2025-2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef _FSL_DC_FB_DCIF_H_
#define _FSL_DC_FB_DCIF_H_

#include "fsl_dc_fb.h"
#include "fsl_dcif.h"

/*
 * Change log:
 *
 *   1.1.0
 *     - Add configurable AXI read transaction and payload sizes.
 *
 *   1.0.0
 *     - Initial version
 */

/*!
 * @addtogroup dc_fb_dcif
 * @{
 */

/*******************************************************************************
 * Definitions
 ******************************************************************************/

#define DC_FB_DCIF_MAX_LAYER                 ((uint32_t)DCIF_L_COUNT)
#define DC_FB_DCIF_DEFAULT_PIXEL_FORMAT      kVIDEO_PixelFormatRGB565
#define DC_FB_DCIF_DEFAULT_BYTE_PER_PIXEL    2U

/*! @brief Data for DCIF display controller layer. */
typedef struct _dc_fb_dcif_layer
{
    bool enabled;                    /*!< The layer is enabled. */
    volatile bool framePending;      /*!< New frame pending. */
    volatile bool shadowLoadPending; /*!< Shadow load pending. */
    void *activeBuffer;              /*!< The frame buffer which is shown. */
    void *inactiveBuffer;            /*!< The frame buffer which will be shown. */
    dc_fb_info_t fbInfo;             /*!< Current frame buffer configuration. */
    dc_fb_callback_t callback;       /*!< Callback for buffer switch off. */
    void *cbParam;                   /*!< Callback parameter. */
} dc_fb_dcif_layer_t;

/*! @brief Data for DCIF display controller driver handle. */
typedef struct _dc_fb_dcif_handle
{
    DCIF_Type *dcif;                                 /*!< DCIF peripheral. */
    uint8_t initTimes;                                     /*!< How many times the DC is initialized. */
    uint16_t height;                                       /*!< Panel height. */
    uint16_t width;                                        /*!< Panel width. */
    uint8_t domain;                                        /*!< Domain used for interrupt. */
    dc_fb_dcif_layer_t layers[DC_FB_DCIF_MAX_LAYER]; /*!< Information of the layer. */
} dc_fb_dcif_handle_t;

/*! @brief Configuration for DCIF display controller driver handle. */
typedef struct _dc_fb_dcif_config
{
    DCIF_Type *dcif;        /*!< DCIF peripheral. */
    uint16_t width;         /*!< Width of the panel. */
    uint16_t height;        /*!< Height of the panel. */
    uint16_t hsw;           /*!< HSYNC pulse width. */
    uint16_t hfp;           /*!< Horizontal front porch. */
    uint16_t hbp;           /*!< Horizontal back porch. */
    uint16_t vsw;           /*!< VSYNC pulse width. */
    uint16_t vfp;           /*!< Vertical front porch. */
    uint16_t vbp;           /*!< Vertical back porch. */
    uint32_t polarityFlags; /*!< Control flags, OR'ed value of @ref _dcif_polarity_flags. */
    uint8_t domain;         /*!< Domain used for interrupt. */
    dcif_dpi_output_format_t output;         /*!< DPI output format. */
    dcif_layer_transaction_size_t transactionSize; /*!< AXI read transaction size (T_SIZE) for each layer.
                                                       Zero selects 64 bytes. */
    dcif_layer_payload_size_t payloadSize; /*!< AXI read payload size (P_SIZE) for each layer, at least
                                               transactionSize. Zero selects 64 bytes. */
} dc_fb_dcif_config_t;

extern const dc_fb_ops_t g_dcFbOpsDcif;

/*******************************************************************************
 * API
 ******************************************************************************/

#if defined(__cplusplus)
extern "C" {
#endif

status_t DC_FB_DCIF_Init(const dc_fb_t *dc);
status_t DC_FB_DCIF_Deinit(const dc_fb_t *dc);
status_t DC_FB_DCIF_EnableLayer(const dc_fb_t *dc, uint8_t layer);
status_t DC_FB_DCIF_DisableLayer(const dc_fb_t *dc, uint8_t layer);
status_t DC_FB_DCIF_SetLayerConfig(const dc_fb_t *dc, uint8_t layer, dc_fb_info_t *fbInfo);
status_t DC_FB_DCIF_GetLayerDefaultConfig(const dc_fb_t *dc, uint8_t layer, dc_fb_info_t *fbInfo);
status_t DC_FB_DCIF_SetFrameBuffer(const dc_fb_t *dc, uint8_t layer, void *frameBuffer);
uint32_t DC_FB_DCIF_GetProperty(const dc_fb_t *dc);
void DC_FB_DCIF_SetCallback(const dc_fb_t *dc, uint8_t layer, dc_fb_callback_t callback, void *param);
void DC_FB_DCIF_IRQHandler(const dc_fb_t *dc);

#if defined(__cplusplus)
}
#endif

/*! @} */

#endif /* _FSL_DC_FB_DCIF_H_ */
