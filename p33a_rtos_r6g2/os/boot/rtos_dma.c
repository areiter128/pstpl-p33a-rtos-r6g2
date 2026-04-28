/*
 * @file    rtos_dma.c
 * @brief   Target device Direct Memory Access controller module configuration routines
 * @author  M91406
 * @date    10/16/2018
 * @version 1.0.6
 */

#include <xc_tdal.h> // include target device abstraction layer

/****************************************************************************************************
 * @ingroup os-layer-library-dma-private-functions 
 * @brief Default RESET configuration of DMA module 
 *
 * @details
 *  Default configuration of the DMA module SFRs with all its registers 
 *  being reset to their default state when the device comes out of RESET.
 *  The minimum and maximum addresses specifying the memory range addressable
 *  by the DMA module affects/limits all DMA channels. 
 *  (Please read the device data sheet for details)
 * 
 *  Programmers can use this template to reset a previously set DMA module
 *  configuration when it's not used anymore or to ensure a known startup
 *  condition before writing individual configurations to its SFRs.
 * 
 *************************************************************************************************** */
static const DMA_t osDmaDefaultConfig = 
{
    .DMACON.value = 0x00000000, ///< DMA Module disabled, DMA Run In Idle Mode, Channel Fixed Priority Scheme Selection
    .DMABUF.value = 0x00000000, ///< clear DMA buffer
    .DMAL.value   = P33A_DACL_DEFAULT, ///< DMA address range minimum is reset to Default
    .DMAH.value   = P33A_DACH_DEFAULT, ///< DMA address range maximum is reset to Default
};

/***********************************************************************************
 * @ingroup os-layer-library-dsp-public-functions 
 * @brief   Digital Signal Processor initialization
 * @return  unsigned integer (0=failure, 1=success)
 * 
 * @details
 *   This routine initializes the default configuration of the 
 *   DSP core for performing SMPS control loop libraries.
 *   If any other section of the firmware needs to use the DSP 
 *   with different settings, this code module would have to 
 *   make sure the core configuration is reset to these defaults
 *   when the SMPS control library is executed.
 *  
 * @note: 
 *   The configuration of the control library allows to add its own 
 *   core configuration save & restore cycle in the control code.
 *   Please enable this function in the control loop configuration
 *   if conflicts between different DSP configurations cannot be 
 *   resolved differently within the firmware.
 *   This routine initializes the default configuration of the 
 *   DSP core for performing SMPS control loop libraries.
 *   If any other section of the firmware needs to use the DSP 
 *   with different settings, this code module would have to 
 *   make sure the core configuration is reset to these defaults
 *   when the SMPS control library is executed.
 *  
 *   The configuration of the control library allows to add its own 
 *   core configuration save & restore cycle in the control code.
 *   Please enable this function in the control loop configuration
 *   if conflicts between different DSP configurations cannot be 
 *   resolved differently within the firmware.
 *    
 **********************************************************************************/
int osDma_Initialize(void) { return(p33_Dma_SetConfig(osDmaDefaultConfig)); }

// ________________________________
// end of file

