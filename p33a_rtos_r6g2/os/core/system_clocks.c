/*
 * @file    system_clocks.c
 * @brief   Target device oscillator configuration and information
 * @author  M91406
 * @date    07/02/2026
 * @version 1.0.4
 */

#include <xc_tdal.h> // include target device abstraction layer

/*********************************************************************************
 * @ingroup os-layer-library-fosc-public-functions
 * @brief   Data structure holding the list of most recent clock domain frequencies
 * @details
 *  This data object is used to store all relevant clock domain frequencies
 *  exposing them to modules which require this information for adjusting 
 *  internal clock-dependent settings, such as baud-rates or timer periods.
 *  The frequency values are updated automatically when fundamental oscillator
 *  settings change. However, users can call function p33_UpdateAuxClockFrequencies
 *  at any time to ensure all values are up-to-date.
 * 
 * @see
 *  p33_UpdateAuxClockFrequencies
 **********************************************************************************/
volatile P33A_SYSTEM_CLOCK_t p33_SystemClock;

//volatile P33A_SYSTEM_CLOCK_t p33_SystemClock = 
//{ // Declare unique data object 
//    .Fpri     = 0U,         // External oscillator clock
//    .Fpfrc    = 8000000U,   // Primary RC oscillator = 8 MHz
//    .Fbfrc    = 8000000U,   // Backup RC oscillator = 8 MHz
//    .Flprc    = 32000U,     // Low-Power RC oscillator = 32 kHz
//    .Fcy      = 200000000U, // CPU clock
//    .Fosc     = 200000000U, // CPU clock
//    .Fp       = 200000000U, // CPU/RAM/UPB clock
//    .Fp_std   = 100000000U, // Standard Peripheral Clock (default 1:2 divider)
//    .Fp_slow  = 50000000U,  // Slow Peripheral Clock (default 1:4 divider)
//    .Fpll1    = 200000000U, // PLL1 output clock
//    .Fpll2    = 320000000U, // PLL2 output clock
//    .Fvco1    = 500000000U, // PLL1 VCO output clock
//    .Fvco2    = 800000000U, // PLL2 VCO output clock
//    .Tcy      = 5.0e-9,     // Instruction cycle in seconds
//    .Tp       = 5.0e-9,     // Fast Peripheral bus cycle in seconds
//    .Tp_std   = 10.0e-9,    // Standard Peripheral bus cycle in seconds
//    .Tp_slow  = 20.0e-9,    // Slow Peripheral bus cycle in seconds
//    .Fclk[0]  = 200000000U, // Clock generator #1 output
//    .Fclk[1]  = 8000000U,   // Clock generator #2 output
//    .Fclk[2]  = 8000000U,   // Clock generator #3 output
//    .Fclk[3]  = 200000000U, // Clock generator #4 output
//    .Fclk[4]  = 800000000U, // Clock generator #5 output
//    .Fclk[5]  = 32000000U,  // Clock generator #6 output
//    .Fclk[6]  = 500000000U, // Clock generator #7 output
//    .Fclk[7]  = 320000000U, // Clock generator #8 output
//    .Fclk[8]  = 320000000U, // Clock generator #9 output
//    .Fclk[9]  = 80000000U,  // Clock generator #10 output
//    .Fclk[10] = 400000000U, // Clock generator #11 output
//    .Fclk[11] = 320000000U, // Clock generator #12 output
//    .Fclk[12] = 200000000U, // Clock generator #13 output
//    .Fclk[13] = 200000000U  // Clock generator #14 output
//};

// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// Private Function Prototypes
static int SystemClock_UpdatePllFrequency(int pllInstance);
static int SystemClock_UpdateClkGenFrequency(int pllInstance);

// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// Public Functions

int rtos_SystemClock_SetExternalClockFrequency(uint_t frequencyHz)
{
    p33_SystemClock.Fpri = frequencyHz;
    
    return(1);
}

int rtos_SystemClock_Update(void)
{
    int retval=1U;
    
    p33_SystemClock.Fpfrc = CLK_PFRC_DEFAULT;
    p33_SystemClock.Fbfrc = CLK_BFRC_DEFAULT;
    p33_SystemClock.Flprc = CLK_LPFRC_DEFAULT;
    
    retval &= SystemClock_UpdatePllFrequency(1U);
    retval &= SystemClock_UpdatePllFrequency(2U);
    
    for (int i=1; i<=p33_ClkGenInstances; i++)
    {
        retval &= SystemClock_UpdateClkGenFrequency(i);
    }
    
    p33_SystemClock.Fosc = p33_SystemClock.Fclk[CLKGEN_UPB - 1U];
    p33_SystemClock.Fcy = p33_SystemClock.Fclk[CLKGEN_UPB - 1U];
    p33_SystemClock.Fp = p33_SystemClock.Fclk[CLKGEN_UPB - 1U];
    p33_SystemClock.Fp_std = (p33_SystemClock.Fp >> 1U);
    p33_SystemClock.Fp_slow = (p33_SystemClock.Fp >> 2U);

    p33_SystemClock.Tcy = 1.0 / (long double)p33_SystemClock.Fcy;
    p33_SystemClock.Tp = 1.0 / (long double)p33_SystemClock.Fp;
    p33_SystemClock.Tp_std = 2.0 * p33_SystemClock.Tp;
    p33_SystemClock.Tp_slow = 4.0 * p33_SystemClock.Tp;
    
    return(retval);
}

// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// Private Functions

static int SystemClock_UpdatePllFrequency(int pllInstance)
{
    int retval=1U;
    
    if (false == p33_PllInstance_Exists(pllInstance))
    { return(0); }
    
    volatile PLL_t* pll = p33_PllInstance_GetHandle(pllInstance);
    if (NULL == pll) { return(0); }
    
    volatile uint_t clk = 0U;
    volatile uint_t vco = 0U;
    
    switch (pll->PLLCON.bits.COSC)
    {
        case PLLSRC_PFRC:
            clk = CLK_PFRC_DEFAULT; 
            break;
            
        case PLLSRC_BFRC:
            clk = CLK_BFRC_DEFAULT; 
            break;
            
        case PLLSRC_POSC:
            clk = p33_SystemClock.Fpri;
            break;
            
        default: return(0U);
    }
    
    clk *= (uint_t)pll->PLLDIV.bits.PLLFBDIV;
    vco = clk;
    
    clk /= (uint_t)pll->PLLDIV.bits.PLLPRE;
    clk /= (uint_t)pll->PLLDIV.bits.POSTDIV1;
    clk /= (uint_t)pll->PLLDIV.bits.POSTDIV2;

    uint_t div = (uint_t)(0 == pll->VCODIV.bits.INTDIV ? 1U : (pll->VCODIV.bits.INTDIV << 1));
    vco /= div;
    
    Nop();
    Nop();

    switch (pllInstance)
    {
        case 1U:
            p33_SystemClock.Fpll1 = clk;
            p33_SystemClock.Fvco1 = vco;
            break;

        case 2U:
            p33_SystemClock.Fpll2 = clk;
            p33_SystemClock.Fvco2 = vco;
            break;
    }
    
    return(retval);
}

static int SystemClock_UpdateClkGenFrequency(int clkInstance)
{
    int retval=1U;
    
    if (false == p33_ClkGen_Exists(clkInstance))
    { return(0); }
    
    volatile CLKxGEN_t* clk = p33_ClkGen_GetHandle(clkInstance);
    if (NULL == clk) { return(0); }
    
    uint_t freq = 0U;
    
    switch (clk->CLKCON.bits.COSC)
    {
        case CLKSRC_PFRC:
            freq = CLK_PFRC_DEFAULT; 
            break;
            
        case CLKSRC_BFRC:
            freq = CLK_BFRC_DEFAULT; 
            break;
            
        case CLKSRC_POSC:
            freq = p33_SystemClock.Fpri;
            break;

        case CLKSRC_LPRC:
            freq = CLK_LPFRC_DEFAULT;
            break;
            
        case CLKSRC_PLL1:
            freq = p33_SystemClock.Fpll1;
            break;
            
        case CLKSRC_PLL2:
            freq = p33_SystemClock.Fpll2;
            break;
            
        case CLKSRC_VCO1:
            freq = p33_SystemClock.Fvco1;
            break;
            
        case CLKSRC_VCO2:
            freq = p33_SystemClock.Fvco2;
            break;
            
        default: return(0U);
    }
    
    Nop();
    Nop();

    uint_t div = (uint_t)(0 == clk->CLKDIV.bits.INTDIV ? 1U : (clk->CLKDIV.bits.INTDIV << 1));
    freq /= div;
    p33_SystemClock.Fclk[clkInstance-1] = freq;
    
    Nop();
    Nop();

    return(retval);
}
