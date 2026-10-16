/*
 * Copyright 2018-2019,2025-2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "fsl_device_registers.h"
#include "fsl_adapter_timer.h"
#include "fsl_tpm.h"

/* Correct tpm instance index in TPM_BASE_PTRS */
#if defined(TPM0)
#define TPM_INSTANCE_MAX_INDEX FSL_FEATURE_SOC_TPM_COUNT
#else
#define TPM_INSTANCE_MAX_INDEX (FSL_FEATURE_SOC_TPM_COUNT + 1)
#endif

typedef struct _hal_timer_handle_struct_t
{
    uint32_t timeout;
    uint32_t timerClock_Hz;
    hal_timer_callback_t callback;
    void *callbackParam;
    uint8_t instance;
} hal_timer_handle_struct_t;

/*******************************************************************************
 * Variables
 ******************************************************************************/

static TPM_Type *const s_TPMBase[] = TPM_BASE_PTRS;
static IRQn_Type const mTPMIrqId[] = TPM_IRQS;

static hal_timer_handle_struct_t *s_halTimerState[sizeof(s_TPMBase) / sizeof(TPM_Type *)];

/************************************************************************************
*************************************************************************************
* Private prototypes
*************************************************************************************
************************************************************************************/

/************************************************************************************
*************************************************************************************
* Private memory declarations
*************************************************************************************
************************************************************************************/
static void HAL_TimerInterruptHandle(uint8_t instance)
{
    TPM_ClearStatusFlags(s_TPMBase[instance], (uint32_t)kTPM_TimeOverflowFlag);
    if (s_halTimerState[instance]->callback != NULL)
    {
        s_halTimerState[instance]->callback(s_halTimerState[instance]->callbackParam);
    }
}
static uint8_t HAL_TimerGetInstance(hal_timer_handle_t halTimerHandle)
{
    hal_timer_handle_struct_t *halTimerState = halTimerHandle;

    return halTimerState->instance;
}

static void HAL_TimerHwInit(hal_timer_handle_t halTimerHandle)
{
    hal_timer_handle_struct_t *halTimerState = halTimerHandle;
    IRQn_Type irqId;
    tpm_config_t tpmInfo;
    uint8_t instance = 0;

    assert(halTimerHandle != NULL);
    TPM_GetDefaultConfig(&tpmInfo);
    instance = halTimerState->instance;
    /* Initialize TPM module */
    tpmInfo.prescale = kTPM_Prescale_Divide_128;
    TPM_Init(s_TPMBase[instance], (void *)&tpmInfo);
    TPM_StopTimer(s_TPMBase[instance]);

    /* Set the timer to be in free-running mode */
    s_TPMBase[instance]->MOD  = 0xFFFFU;
    s_halTimerState[instance] = halTimerHandle;
    (void)HAL_TimerUpdateTimeout(halTimerHandle, halTimerState->timeout);

    /* Install ISR */
    irqId = mTPMIrqId[instance];
    TPM_EnableInterrupts(s_TPMBase[instance], (uint32_t)kTPM_TimeOverflowInterruptEnable);

    NVIC_SetPriority(irqId, HAL_TIMER_ISR_PRIORITY);
    (void)EnableIRQ(irqId);
}

void TPM0_IRQHandler(void);

void TPM0_IRQHandler(void)
{
    HAL_TimerInterruptHandle(0);
    SDK_ISR_EXIT_BARRIER;
}

#if (TPM_INSTANCE_MAX_INDEX > 1U)
void TPM1_IRQHandler(void);
void TPM1_IRQHandler(void)
{
    HAL_TimerInterruptHandle(1);
    SDK_ISR_EXIT_BARRIER;
}
#endif

#if (TPM_INSTANCE_MAX_INDEX > 2U)
void TPM2_IRQHandler(void);
void TPM2_IRQHandler(void)
{
    HAL_TimerInterruptHandle(2);
    SDK_ISR_EXIT_BARRIER;
}
#endif

#if (TPM_INSTANCE_MAX_INDEX > 3U)
void TPM3_IRQHandler(void);
void TPM3_IRQHandler(void)
{
    HAL_TimerInterruptHandle(3);
    SDK_ISR_EXIT_BARRIER;
}
#endif

#if (TPM_INSTANCE_MAX_INDEX > 4U)
void TPM4_IRQHandler(void);
void TPM4_IRQHandler(void)
{
    HAL_TimerInterruptHandle(4);
    SDK_ISR_EXIT_BARRIER;
}
#endif

#if (TPM_INSTANCE_MAX_INDEX > 5U)
void TPM5_IRQHandler(void);
void TPM5_IRQHandler(void)
{
    HAL_TimerInterruptHandle(5);
    SDK_ISR_EXIT_BARRIER;
}
#endif

#if (TPM_INSTANCE_MAX_INDEX > 6U)
void TPM6_IRQHandler(void);
void TPM6_IRQHandler(void)
{
    HAL_TimerInterruptHandle(6);
    SDK_ISR_EXIT_BARRIER;
}
#endif

#if (TPM_INSTANCE_MAX_INDEX > 7U)
void TPM7_IRQHandler(void);
void TPM7_IRQHandler(void)
{
    HAL_TimerInterruptHandle(7);
    SDK_ISR_EXIT_BARRIER;
}
#endif

#if (TPM_INSTANCE_MAX_INDEX > 8U)
void TPM8_IRQHandler(void);
void TPM8_IRQHandler(void)
{
    HAL_TimerInterruptHandle(8);
    SDK_ISR_EXIT_BARRIER;
}
#endif

#if defined(HSP__QTPM_0)
void HSP__QTPM_0_IRQHandler(void);
void HSP__QTPM_0_IRQHandler(void)
{
    HAL_TimerInterruptHandle((uint8_t)TPM_GetInstance(HSP__QTPM_0));
    SDK_ISR_EXIT_BARRIER;
}
#endif /* HSP__QTPM_0 */

#if defined(HSP__QTPM_1)
void HSP__QTPM_1_IRQHandler(void);
void HSP__QTPM_1_IRQHandler(void)
{
    HAL_TimerInterruptHandle((uint8_t)TPM_GetInstance(HSP__QTPM_1));
    SDK_ISR_EXIT_BARRIER;
}
#endif /* HSP__QTPM_1 */

#if defined(HSP__QTPM_2)
void HSP__QTPM_2_IRQHandler(void);
void HSP__QTPM_2_IRQHandler(void)
{
    HAL_TimerInterruptHandle((uint8_t)TPM_GetInstance(HSP__QTPM_2));
    SDK_ISR_EXIT_BARRIER;
}
#endif /* HSP__QTPM_2 */

#if defined(HSP__QTPM_3)
void HSP__QTPM_3_IRQHandler(void);
void HSP__QTPM_3_IRQHandler(void)
{
    HAL_TimerInterruptHandle((uint8_t)TPM_GetInstance(HSP__QTPM_3));
    SDK_ISR_EXIT_BARRIER;
}
#endif /* HSP__QTPM_3 */

#if defined(WAKE__QTPM_0)
void WAKE__QTPM_0_IRQHandler(void);
void WAKE__QTPM_0_IRQHandler(void)
{
    HAL_TimerInterruptHandle((uint8_t)TPM_GetInstance(WAKE__QTPM_0));
    SDK_ISR_EXIT_BARRIER;
}
#endif /* WAKE__QTPM_0 */

#if defined(WAKE__QTPM_1)
void WAKE__QTPM_1_IRQHandler(void);
void WAKE__QTPM_1_IRQHandler(void)
{
    HAL_TimerInterruptHandle((uint8_t)TPM_GetInstance(WAKE__QTPM_1));
    SDK_ISR_EXIT_BARRIER;
}
#endif /* WAKE__QTPM_1 */

#if defined(WAKE__QTPM_2)
void WAKE__QTPM_2_IRQHandler(void);
void WAKE__QTPM_2_IRQHandler(void)
{
    HAL_TimerInterruptHandle((uint8_t)TPM_GetInstance(WAKE__QTPM_2));
    SDK_ISR_EXIT_BARRIER;
}
#endif /* WAKE__QTPM_2 */

#if defined(WAKE__QTPM_3)
void WAKE__QTPM_3_IRQHandler(void);
void WAKE__QTPM_3_IRQHandler(void)
{
    HAL_TimerInterruptHandle((uint8_t)TPM_GetInstance(WAKE__QTPM_3));
    SDK_ISR_EXIT_BARRIER;
}
#endif /* WAKE__QTPM_3 */

/************************************************************************************
*************************************************************************************
* Public functions
*************************************************************************************
************************************************************************************/
hal_timer_status_t HAL_TimerInit(hal_timer_handle_t halTimerHandle, hal_timer_config_t *halTimerConfig)
{
    hal_timer_handle_struct_t *halTimerState = halTimerHandle;
    tpm_config_t tpmInfo;

    MCUX_BUILD_ASSERT(sizeof(hal_timer_handle_struct_t) <= HAL_TIMER_HANDLE_SIZE, "HAL_TIMER_HANDLE_SIZE too small");
    assert(halTimerConfig != NULL);
    assert(halTimerHandle != NULL);
    assert(halTimerConfig->instance < (sizeof(s_TPMBase) / sizeof(TPM_Type *)));

    halTimerState->timeout  = halTimerConfig->timeout;
    halTimerState->instance = halTimerConfig->instance;
    assert(s_TPMBase[halTimerState->instance] != NULL);

    /* TPM clock divide by 128 */
    tpmInfo.prescale             = kTPM_Prescale_Divide_128;
    halTimerState->timerClock_Hz = halTimerConfig->srcClock_Hz / (1UL << (uint8_t)tpmInfo.prescale);

    HAL_TimerHwInit(halTimerHandle);
    return kStatus_HAL_TimerSuccess;
}
void HAL_TimerDeinit(hal_timer_handle_t halTimerHandle)
{
    assert(halTimerHandle != NULL);
    assert(halTimerHandle != NULL);

    s_halTimerState[HAL_TimerGetInstance(halTimerHandle)] = NULL;
    TPM_Deinit(s_TPMBase[HAL_TimerGetInstance(halTimerHandle)]);
}
/*************************************************************************************/
void HAL_TimerEnable(hal_timer_handle_t halTimerHandle)
{
    assert(halTimerHandle != NULL);
    TPM_StartTimer(s_TPMBase[HAL_TimerGetInstance(halTimerHandle)], kTPM_SystemClock);
}

/*************************************************************************************/
void HAL_TimerDisable(hal_timer_handle_t halTimerHandle)
{
    assert(halTimerHandle != NULL);
    TPM_StopTimer(s_TPMBase[HAL_TimerGetInstance(halTimerHandle)]);
}

/*************************************************************************************/
void HAL_TimerInstallCallback(hal_timer_handle_t halTimerHandle, hal_timer_callback_t callback, void *callbackParam)
{
    assert(halTimerHandle != NULL);
    s_halTimerState[HAL_TimerGetInstance(halTimerHandle)]->callback      = callback;
    s_halTimerState[HAL_TimerGetInstance(halTimerHandle)]->callbackParam = callbackParam;
}
hal_timer_time_t HAL_TimerGetMaxTimeout(hal_timer_handle_t halTimerHandle)
{
    assert(halTimerHandle != NULL);

    return (uint32_t)COUNT_TO_USEC(((uint64_t)0xFFFFU - (uint64_t)1000),
                                   (s_halTimerState[HAL_TimerGetInstance(halTimerHandle)]->timerClock_Hz));
}
/* return micro us */
uint32_t HAL_TimerGetCurrentTimerCount(hal_timer_handle_t halTimerHandle)
{
    assert(halTimerHandle != NULL);

    return (uint32_t)COUNT_TO_USEC((uint64_t)TPM_GetCurrentTimerCount(s_TPMBase[HAL_TimerGetInstance(halTimerHandle)]),
                                   (s_halTimerState[HAL_TimerGetInstance(halTimerHandle)]->timerClock_Hz));
}

hal_timer_status_t HAL_TimerUpdateTimeout(hal_timer_handle_t halTimerHandle, hal_timer_time_t timeout)
{
    uint32_t tickCount;
    assert(halTimerHandle != NULL);

    s_halTimerState[HAL_TimerGetInstance(halTimerHandle)]->timeout = timeout;
    tickCount = (uint32_t)USEC_TO_COUNT((s_halTimerState[HAL_TimerGetInstance(halTimerHandle)]->timeout),
                                        (s_halTimerState[HAL_TimerGetInstance(halTimerHandle)]->timerClock_Hz));
    s_TPMBase[HAL_TimerGetInstance(halTimerHandle)]->CNT = 0;
    TPM_SetTimerPeriod(s_TPMBase[HAL_TimerGetInstance(halTimerHandle)], tickCount);
    return kStatus_HAL_TimerSuccess;
}

void HAL_TimerExitLowpower(hal_timer_handle_t halTimerHandle)
{
    assert(halTimerHandle != NULL);
    HAL_TimerHwInit(halTimerHandle);
}

void HAL_TimerEnterLowpower(hal_timer_handle_t halTimerHandle)
{
    assert(halTimerHandle != NULL);
}

hal_timer_time_t HAL_TimerGetCurrentTicks(hal_timer_handle_t halTimerHandle)
{
    /* NOT IMPLEMENTED */
    assert(false);
    return 0;
}

void HAL_TimerUpdateMatchValueInTicks(hal_timer_handle_t halTimerHandle, hal_timer_time_t matchValue)
{
    /* NOT IMPLEMENTED */
    assert(false);
}
