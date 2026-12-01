/*
 * Copyright (c) 2026 Synaptics Incorporated
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <errno.h>
#include <stdint.h>
#include <string.h>

#include <zephyr/cache.h>
#include <zephyr/init.h>
#include <zephyr/irq.h>
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/counter.h>
#include <zephyr/drivers/timer/system_timer_lpm.h>
#include <zephyr/drivers/timer/system_timer.h>
#include <zephyr/drivers/watchdog.h>
#include <zephyr/pm/pm.h>
#include <zephyr/pm/device.h>

#include <zephyr/sys/atomic.h>
#include <zephyr/sys/sys_io.h>
#include <zephyr/sys/util.h>

#include <soc.h>
#include "soc_regs.h"

#define SRW1500_PPU_PWP_OFFSET                 0x000u
#define SRW1500_PPU_DYNAMIC_ENABLE             BIT(8)
#define SRW1500_PPU_POLICY_ON                  0x0u
#define SRW1500_PPU_POLICY_MEM_RET             0x2u
#define SRW1500_PPU_POLICY_FULL_RET            0x5u

#define SRW1500_GBL_SEC_PWR_CTRL_WAKE_MASK      0x504u
#define SRW1500_GBL_SEC_MCU_STATUS              0x044u
#define SRW1500_GBL_SEC_MCU_PLL_CTRL            0x300u
#define SRW1500_GBL_SEC_MCU_IO_PLL_CTRL         0x304u
#define SRW1500_GBL_SEC_MCU_RCOSC_STS           0x314u
#define SRW1500_GBL_SEC_MCU_CLKOUT_CTRL         0x318u
#define SRW1500_GBL_SEC_LFRCOSC_CTRL            0x30Cu

#define SRW1500_GGC_PINMUX_CTL0                0x00u
#define SRW1500_GGC_PAD_REG0                   0x010u

#define SRW1500_GGC_MCU_XTAL_CTL_1              0xF04u
#define SRW1500_GGC_MCU_XTAL_CTL_3              0xF0Cu

#define SRW1500_GCI_INDIRECT_ADDR               0x040u
#define SRW1500_GCI_CHIP_CTRL                   0x200u
#define SRW1500_GCI_LHL_MAIN_CONTROL            0xC04
#define SRW1500_GCI_GPIO_INT_STATUS             0xCC0u
#define SRW1500_GCI_WL_STATE                    0x604u
#define SRW1500_GCI_BT_STATE                    0x608u

#define SRW1500_GCI_DEVICE_WAKE_ACTIVE          BIT(8)

#define SRW1500_WAKE_VALID_MASK                 (SRW1500_WAKE0_SDIO_CMD | \
						 SRW1500_WAKE1_GPIO5 | SRW1500_WAKE2_GPIO0 | \
						 SRW1500_WAKE3_BT_UART_TXD | SRW1500_WAKE4_BT_DEV_WAKE | \
						 SRW1500_WAKE_WDT_SLOW | SRW1500_WAKE_WDT_SLOW_RST | \
						 SRW1500_WAKE_SLOW_CLK_TIMER | SRW1500_WAKE_CSYS_PWRUP | \
						 SRW1500_WAKE_WLAN | SRW1500_WAKE_BT)
#define SRW1500_GPIO_WAKE_MASK                 (SRW1500_WAKE0_SDIO_CMD | \
						 SRW1500_WAKE1_GPIO5 | SRW1500_WAKE2_GPIO0 | \
						 SRW1500_WAKE3_BT_UART_TXD | \
						 SRW1500_WAKE4_BT_DEV_WAKE)
#define SRW1500_GPIO_POLARITY_MASK             0x1Fu

#define SRW1500_SLOW_TIMER_NODE                DT_NODELABEL(timer_slowclk)
#define SRW1500_SYS_COUNTER_NODE               DT_NODELABEL(sys_counter)

#define SRW1500_SLOW_TIMER_BASE                DT_REG_ADDR(SRW1500_SLOW_TIMER_NODE)
#define SRW1500_SLOW_TIMER_FREQ                \
	DT_PROP(DT_CLOCKS_CTLR(SRW1500_SLOW_TIMER_NODE), clock_frequency)
#define SRW1500_SLOW_TIMER_VALUE               0x004u
#define SRW1500_SLOW_TIMER_RELOAD              0x008u
#define SRW1500_SLOW_TIMER_CTRL                0x000u
#define SRW1500_SLOW_TIMER_INTSTATUS           0x00Cu
#define SRW1500_SLOW_TIMER_ENABLE              BIT(0)
#define SRW1500_SLOW_TIMER_INT_CLEAR           BIT(0)

#define SRW1500_SYS_COUNTER_CNTCR_EN           BIT(0)


#define SRW1500_PLL_BYP_MUX_SEL                 BIT(7)
#define SRW1500_PLL_REF_SEL                     BIT(8)
#define SRW1500_HFXTAL_CLK_REQ                  BIT(3)
#define SRW1500_CLK_VALID                       BIT(5)
#define SRW1500_HFRCOSC_FAILSAFE_ACTIVE         BIT(2)
#define SRW1500_CPDLPSTATE_LOGIC_RET            (0x2u | (0x2u << 4))
#define SRW1500_CPDLPSTATE_STANDBY_OR_MEM_RET   (0x3u | (0x3u << 4) | (0x3u << 8))
#define SRW1500_MCU_MAIN_DIV_CHANGE_EN            BIT(1)
#define SRW1500_MCU_MAIN_DCTRL_SHIFT              2u
#define SRW1500_MCU_MAIN_DCTRL_MASK               (0xFFu << SRW1500_MCU_MAIN_DCTRL_SHIFT)
#define SRW1500_SER_XSPI_DIV_CHANGE_EN            BIT(1)
#define SRW1500_SER_XSPI_DCTRL_SHIFT              2u
#define SRW1500_SER_XSPI_DCTRL_MASK               (0xFu << SRW1500_SER_XSPI_DCTRL_SHIFT)

#define SRW1500_GBL_SEC_PWR_CTRL_PCSM_DLY_REG5   (SRW1500_GBL_SEC_BASE + 0x0520u)
#define SRW1500_PCSM_DLY_LGC_RET2ON_MASK         0x000000FFu
#define SRW1500_PCSM_DLY_LGC_ON_MASK             0x0000FF00u
#define SRW1500_PCSM_DLY_LGC_DELAY               0x000000F0u


#define SRW1500_GGC_PWR_CTL_REG            (SRW1500_GGC_BASE + 0x0080u)
#define SRW1500_GGC_CURRENT_LIMIT_SW_MASK  (0x3u << 18)
#define SRW1500_GGC_CURRENT_LIMIT_SW_3     (0x3u << 18)

static const struct pm_state_info cpu_states[] =
    PM_STATE_INFO_LIST_FROM_DT_CPU(DT_NODELABEL(cpu0));

/* Default to logic retention; the PM shell can select another available state. */
static atomic_t requested_pm_state = ATOMIC_INIT(PM_STATE_SUSPEND_TO_IDLE);

struct wake_irq {
	uint16_t event_bit;
	uint8_t source_code;
	uint8_t irq;
};

struct gpio_wake {
	uint16_t event_bit;
	uint8_t pad;
	uint8_t gci_index;
	uint8_t gci_shift;
};

static const struct wake_irq wake_irqs[] = {
	{ SRW1500_WAKE0_SDIO_CMD, 1, 0 },
	{ SRW1500_WAKE1_GPIO5, 2, 1 },
	{ SRW1500_WAKE2_GPIO0, 3, 2 },
	{ SRW1500_WAKE3_BT_UART_TXD, 4, 3 },
	{ SRW1500_WAKE4_BT_DEV_WAKE, 5, 4 },
	{ SRW1500_WAKE_WDT_SLOW, 6, 5 },
	{ SRW1500_WAKE_WDT_SLOW_RST, 7, 6 },
	{ SRW1500_WAKE_SLOW_CLK_TIMER, 8, 7 },
	{ SRW1500_WAKE_CSYS_PWRUP, 9, 8 },
	{ SRW1500_WAKE_WLAN, 10, 9 },
	{ SRW1500_WAKE_BT, 11, 10 },
};

static const struct gpio_wake gpio_wakes[] = {
	/* WAKE0 SDIO_CMD: GCI mux 2, nibble 1; MCU_GPIO15 pad. */
	{ SRW1500_WAKE0_SDIO_CMD, 15, 2, 4 },
	/* WAKE1 GPIO5: GCI mux 0, nibble 5; MCU_GPIO25 pad. */
	{ SRW1500_WAKE1_GPIO5, 25, 0, 20 },
	/* WAKE1 GPIO0: GCI mux 0, nibble 0; MCU_GPIO30 pad. */
	{ SRW1500_WAKE2_GPIO0, 30, 0, 0 },
	/* WAKE3 BT_UART_TXD is the special GCI mux register 27, nibble 6. */
	{ SRW1500_WAKE3_BT_UART_TXD, 6, 27, 24 },
	/* WAKE4 BT_DEV_WAKE: GCI mux 1, nibble 1; MCU_GPIO10 pad. */
	{ SRW1500_WAKE4_BT_DEV_WAKE, 10, 1, 4 },
};


static atomic_t sleep_disable_mask =
	ATOMIC_INIT(BIT(SRW1500_SLEEP_BLOCKER_APP));
static uint16_t wake_event_mask = SRW1500_WAKE0_SDIO_CMD |
				 SRW1500_WAKE_WLAN;
static uint16_t wake_polarity_mask = BIT(0); /* SDIO_CMD is pulled up. */

static uint32_t saved_mcu_pll_ctrl;
static uint32_t saved_io_pll_ctrl;
static bool clock_state_saved;
static bool xtal_was_stopped;
static bool pm_state_prepared;
static bool slow_timer_active;
static uint32_t slow_timer_start;
static int32_t idle_ticks = K_TICKS_FOREVER;
/* GPIO13-31 are temporarily switched to GPIO inputs while the MCU sleeps. */
static uint32_t pinmux_sleep_saved_ctl[4];
static uint32_t pinmux_sleep_saved_pad[8];
static bool gpio_config_saved;
enum srw1500_wake_up_src wakeup_source;


static void gci_write_mux(uint8_t index, uint32_t value)
{
	sys_write32(index, SRW1500_GCI_BASE + SRW1500_GCI_INDIRECT_ADDR);
	sys_write32(value, SRW1500_GCI_BASE + SRW1500_GCI_CHIP_CTRL);
}

static uint32_t gci_read_mux(uint8_t index)
{
	sys_write32(index, SRW1500_GCI_BASE + SRW1500_GCI_INDIRECT_ADDR);
	return sys_read32(SRW1500_GCI_BASE + SRW1500_GCI_CHIP_CTRL);
}

static void set_pad_input(uint8_t pin)
{
	uintptr_t address = SRW1500_GGC_BASE + SRW1500_GGC_PAD_REG0 + (pin / 4u) * 4u;
	uint8_t shift = (pin % 4u) * 8u;

	sys_set_bits(address, BIT(shift));
}

static void wake_irq_handler(const void *arg)
{
	uint32_t data = POINTER_TO_UINT(arg);
	uint8_t irq = data >> 8;
	irq_disable(irq);
	NVIC_ClearPendingIRQ((IRQn_Type)irq);
	wakeup_source = (enum srw1500_wake_up_src)irq;
}

static void connect_wake_irqs(void)
{
	int i;
	bool enabled;
	const void *arg;

	for (i = 0; i < ARRAY_SIZE(wake_irqs); i++) {
		/* IRQs 5/6/7 are owned by the watchdog/timer drivers. Preserve their
		 * ISRs; the peripheral interrupts also wake the CPU from WFI.
		 */
		if (wake_irqs[i].event_bit == SRW1500_WAKE_WDT_SLOW ||
		    wake_irqs[i].event_bit == SRW1500_WAKE_WDT_SLOW_RST ||
		    wake_irqs[i].event_bit == SRW1500_WAKE_SLOW_CLK_TIMER) {
			continue;
		}
		enabled = (wake_event_mask & wake_irqs[i].event_bit) != 0U;
		arg = enabled ? UINT_TO_POINTER(
			((uint32_t)wake_irqs[i].irq << 8) | wake_irqs[i].source_code) : NULL;

		irq_connect_dynamic(wake_irqs[i].irq, 0,
				    enabled ? wake_irq_handler : NULL, arg, 0);
	}
}

static void configure_wake_gpio_inputs(void)
{
	int i;
	uint32_t value;
	uint32_t mask;
	const struct gpio_wake *wake;

	for (i = 0; i < ARRAY_SIZE(gpio_wakes); i++) {
		wake = &gpio_wakes[i];

		if ((wake_event_mask & wake->event_bit) == 0U) {
			continue;
		}
		value = gci_read_mux(wake->gci_index);
		mask = 0xFu << wake->gci_shift;
		value = (value & ~mask) | (0xBu << wake->gci_shift);
		gci_write_mux(wake->gci_index, value);
		set_pad_input(wake->pad);
	}
	/* below two register writes should be removed in A2*/
	sys_write32(0x43, SRW1500_GCI_BASE + 0xCD4);
	sys_write32(0x22, SRW1500_GCI_BASE + 0xCB0);
	/* Clear the GPIO wake latch before arming sleep. */
	sys_write32(0xFFu, SRW1500_GCI_BASE + SRW1500_GCI_GPIO_INT_STATUS);
}

static void enable_wake_irqs(void)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(wake_irqs); i++) {
		if ((wake_event_mask & wake_irqs[i].event_bit) != 0U) {
			irq_enable(wake_irqs[i].irq);
		}
	}
}

static bool mcu_can_sleep(void)
{
	int i;
	bool pending = false;

	for (i = 0; i < ARRAY_SIZE(wake_irqs); i++) {
		if (((wake_event_mask & wake_irqs[i].event_bit) != 0U) &&
		    (NVIC_GetPendingIRQ((IRQn_Type)wake_irqs[i].irq) != 0U)) {
			if (wake_irqs[i].event_bit != SRW1500_WAKE_WDT_SLOW &&
			    wake_irqs[i].event_bit != SRW1500_WAKE_WDT_SLOW_RST &&
			    wake_irqs[i].event_bit != SRW1500_WAKE_SLOW_CLK_TIMER) {
				NVIC_ClearPendingIRQ((IRQn_Type)wake_irqs[i].irq);
			}
			pending = true;
		}
	}

	if ((atomic_get(&sleep_disable_mask) != 0) || pending) {
		return false;
	}

#ifdef CONFIG_WIFI_SRW1500
	/* Non-MCU_APP builds let active WLAN or BT device-wake requests veto sleep. */
	if ((sys_read32(SRW1500_GCI_BASE + SRW1500_GCI_WL_STATE) &
	     SRW1500_GCI_DEVICE_WAKE_ACTIVE) != 0U ||
	    (sys_read32(SRW1500_GCI_BASE + SRW1500_GCI_BT_STATE) &
	     SRW1500_GCI_DEVICE_WAKE_ACTIVE) != 0U) {
		return false;
	}
#endif

	return true;
}

static void set_ppu_policy(uint32_t policy)
{
	sys_write32(SRW1500_PPU_DYNAMIC_ENABLE | policy,
		    SRW1500_PPU_BASE + SRW1500_PPU_PWP_OFFSET);
	__DSB();
	__ISB();
}

static void config_clock_pre_sleep(void)
{
	saved_mcu_pll_ctrl = sys_read32(SRW1500_GBL_SEC_BASE + SRW1500_GBL_SEC_MCU_PLL_CTRL);
	saved_io_pll_ctrl = sys_read32(SRW1500_GBL_SEC_BASE + SRW1500_GBL_SEC_MCU_IO_PLL_CTRL);
	clock_state_saved = true;

	/* Run from the RC reference and bypass the PLLs before stopping XTAL. */
	sys_clear_bits(SRW1500_GBL_SEC_BASE + SRW1500_GBL_SEC_MCU_PLL_CTRL, SRW1500_PLL_BYP_MUX_SEL);
	sys_clear_bits(SRW1500_GBL_SEC_BASE + SRW1500_GBL_SEC_MCU_IO_PLL_CTRL,
		       SRW1500_PLL_BYP_MUX_SEL);

	xtal_was_stopped =
		(sys_read32(SRW1500_GBL_SEC_BASE + SRW1500_GBL_SEC_MCU_RCOSC_STS) &
		 SRW1500_HFRCOSC_FAILSAFE_ACTIVE) == 0U;
	if (xtal_was_stopped) {
		/* reset mcu_xtal_pu_core_buf */
		sys_clear_bits(SRW1500_GGC_BASE + SRW1500_GGC_MCU_XTAL_CTL_1,
			       BIT(0));
		/* reset mcu_xtal_pu_core */
		sys_clear_bits(SRW1500_GGC_BASE + SRW1500_GGC_MCU_XTAL_CTL_1,
			       BIT(1));
		/* reset hfxtal_clk_req */
		sys_clear_bits(SRW1500_GBL_SEC_BASE + SRW1500_GBL_SEC_MCU_CLKOUT_CTRL,
			       SRW1500_HFXTAL_CLK_REQ);
		/* change the PLL ref clock from xtal to RC */
		sys_clear_bits(SRW1500_GBL_SEC_BASE + SRW1500_GBL_SEC_MCU_PLL_CTRL,
		       SRW1500_PLL_REF_SEL);
	}
	__DSB();
	__ISB();
}

static inline void nop_delay_cycles(uint32_t cycles)
{
    while (cycles-- != 0U) {
        __asm__ volatile("nop");
    }
}

static void config_clock_post_sleep(void)
{
	uintptr_t cntcr;

	if (!clock_state_saved) {
		return;
	}
	if (xtal_was_stopped) {
		/* set hfxtal_clk_req */
		sys_set_bits(SRW1500_GBL_SEC_BASE + SRW1500_GBL_SEC_MCU_CLKOUT_CTRL,
			     SRW1500_HFXTAL_CLK_REQ);
		/* set mcu_xtal_pu_core */
		sys_set_bits(SRW1500_GGC_BASE + SRW1500_GGC_MCU_XTAL_CTL_1, BIT(1));
		/* set detector enable bit*/
		sys_set_bits(SRW1500_GGC_BASE + SRW1500_GGC_MCU_XTAL_CTL_3, BIT(2));
		nop_delay_cycles(50000);// need min 250us
		/*check HF XTAL Valid*/
		while ((sys_read32(SRW1500_GBL_SEC_BASE + SRW1500_GBL_SEC_MCU_STATUS) &
			SRW1500_CLK_VALID) == 0U) {
			/* wait until the MCU high-frequency clock is valid. */
		}
		sys_set_bits(SRW1500_GGC_BASE + SRW1500_GGC_MCU_XTAL_CTL_1, BIT(0));
		/* set mcu_xtal_pu_core_buf */
	}
	sys_write32(saved_mcu_pll_ctrl,
		    SRW1500_GBL_SEC_BASE + SRW1500_GBL_SEC_MCU_PLL_CTRL);
	sys_write32(saved_io_pll_ctrl,
		    SRW1500_GBL_SEC_BASE + SRW1500_GBL_SEC_MCU_IO_PLL_CTRL);
	clock_state_saved = false;
	__DSB();
	__ISB();


	/* The system counter can lose CNTCR.EN in suspend. Restart it after
	 * restoring clocks so timer0's input counter advances again.
	 */

	cntcr = DT_REG_ADDR(SRW1500_SYS_COUNTER_NODE);
	sys_set_bits(cntcr, SRW1500_SYS_COUNTER_CNTCR_EN);
}

static void configure_wakeup_power_delays(void)
{
	uint32_t value;

	value = sys_read32(SRW1500_GBL_SEC_PWR_CTRL_PCSM_DLY_REG5);
	value = (value & ~(SRW1500_PCSM_DLY_LGC_RET2ON_MASK |
			   SRW1500_PCSM_DLY_LGC_ON_MASK)) |
		(SRW1500_PCSM_DLY_LGC_DELAY |
		 (SRW1500_PCSM_DLY_LGC_DELAY << 8));
	sys_write32(value, SRW1500_GBL_SEC_PWR_CTRL_PCSM_DLY_REG5);

	value = sys_read32(SRW1500_GGC_PWR_CTL_REG);
	value = (value & ~SRW1500_GGC_CURRENT_LIMIT_SW_MASK) |
		SRW1500_GGC_CURRENT_LIMIT_SW_3;
	sys_write32(value, SRW1500_GGC_PWR_CTL_REG);
}

void srw1500_pinmux_config_pre_sleep(void)
{
	uint8_t pin, mux_shift, pad_shift;
	uint32_t mux_mask, mux_value;
	uintptr_t mux_address, pad_address;
	int i;

	for (i = 0; i < ARRAY_SIZE(pinmux_sleep_saved_ctl); i++) {
		pinmux_sleep_saved_ctl[i] = sys_read32(SRW1500_GGC_BASE +
			SRW1500_GGC_PINMUX_CTL0 + i * sizeof(uint32_t));
	}
	for (i = 0; i < ARRAY_SIZE(pinmux_sleep_saved_pad); i++) {
		pinmux_sleep_saved_pad[i] = sys_read32(SRW1500_GGC_BASE +
			SRW1500_GGC_PAD_REG0 + i * sizeof(uint32_t));
	}
	gpio_config_saved = true;

	for (pin = 0U; pin <= 31U; pin++) {
		/* Preserve GPADC and UART2 RX pin configurations. */
		if (pin == 10U || pin == 29U) {
			continue;
		}

		mux_address = SRW1500_GGC_BASE + (pin / 8U) * sizeof(uint32_t);
		mux_shift = (pin % 8U) * 4U;
		mux_mask = 0xFu << mux_shift;
		mux_value = sys_read32(mux_address);
		/* xSPI pins 0-12 use mux mode 1 for GPIO; other pins use mode 0. */
		mux_value = (mux_value & ~mux_mask) |
			((pin <= 12U ? 1U : 0U) << mux_shift);
		sys_write32(mux_value, mux_address);

		pad_address = SRW1500_GGC_BASE + SRW1500_GGC_PAD_REG0 +
			(pin / 4U) * sizeof(uint32_t);
		pad_shift = (pin % 4U) * 8U;
		sys_set_bits(pad_address, BIT(pad_shift));
	}
}

void srw1500_pinmux_config_post_sleep(void)
{
	int i;

	if (!gpio_config_saved) {
		return;
	}

	for (i = 0; i < ARRAY_SIZE(pinmux_sleep_saved_ctl); i++) {
		sys_write32(pinmux_sleep_saved_ctl[i], SRW1500_GGC_BASE +
			SRW1500_GGC_PINMUX_CTL0 + i * sizeof(uint32_t));
	}
	for (i = 0; i < ARRAY_SIZE(pinmux_sleep_saved_pad); i++) {
		sys_write32(pinmux_sleep_saved_pad[i], SRW1500_GGC_BASE +
			SRW1500_GGC_PAD_REG0 + i * sizeof(uint32_t));
	}
	gpio_config_saved = false;
}

enum srw1500_wake_up_src srw1500_get_wakeup_src(void)
{
	return wakeup_source;
}

int srw1500_set_pm_state(enum pm_state state)
{
	if (state != PM_STATE_SUSPEND_TO_IDLE && state != PM_STATE_SUSPEND_TO_RAM &&
	    state != PM_STATE_STANDBY) {
		return -EINVAL;
	}

	for (size_t i = 0; i < ARRAY_SIZE(cpu_states); i++) {
		if (cpu_states[i].state == state) {
			atomic_set(&requested_pm_state, state);
			return 0;
		}
	}

	return -ENOTSUP;
}

void srw1500_set_sleep_ctrl(enum srw1500_sleep_blocker module, bool allow)
{
	atomic_val_t mask;

	if ((unsigned int)module >= SRW1500_SLEEP_BLOCKER_COUNT) {
		return;
	}

	mask = BIT(module);
	if (allow) {
		atomic_and(&sleep_disable_mask, ~mask);
	} else {
		atomic_or(&sleep_disable_mask, mask);
	}
}

int srw1500_configure_wakeup_src(
	const struct wakeup_config *config)
{
	if (config == NULL) {
		return -EINVAL;
	}
	if ((config->event_mask & ~SRW1500_WAKE_VALID_MASK) != 0U ||
	    (config->polarity_mask & ~SRW1500_GPIO_POLARITY_MASK) != 0U) {
		return -EINVAL;
	}
	if ((config->polarity_mask != 0U) &&
	    ((config->event_mask & SRW1500_GPIO_WAKE_MASK) == 0U)) {
		return -EINVAL;
	}

	/* Publish wake routing before starting the timer, so even a short timeout
	 * cannot expire before its SoC wake source has been enabled.
	 */
	/* This timer is only an elapsed-time counter, never a PM wake source. */
	wake_event_mask = config->event_mask & ~SRW1500_WAKE_SLOW_CLK_TIMER;
	wake_polarity_mask = config->polarity_mask;
	connect_wake_irqs();
	sys_write32((uint32_t)wake_event_mask |
		    ((uint32_t)config->polarity_mask << 16),
		    SRW1500_GBL_SEC_BASE + SRW1500_GBL_SEC_PWR_CTRL_WAKE_MASK);
	return 0;
}

int srw1500_get_configured_wakeup_src(
	struct wakeup_config *config)
{
	if (config == NULL) {
		return -EINVAL;
	}

	config->event_mask = wake_event_mask;
	config->polarity_mask = wake_polarity_mask;
	return 0;
}

void z_sys_clock_lpm_enter(uint64_t max_lpm_time_us)
{
	enum pm_state requested_state;

	ARG_UNUSED(max_lpm_time_us);
	requested_state = (enum pm_state)atomic_get(&requested_pm_state);
	if (requested_state != PM_STATE_STANDBY) {
		/* Use the slow timer only to measure elapsed time; never enable its IRQ. */
		sys_write32(0U, SRW1500_SLOW_TIMER_BASE + SRW1500_SLOW_TIMER_CTRL);
		sys_write32(SRW1500_SLOW_TIMER_INT_CLEAR,
		    SRW1500_SLOW_TIMER_BASE + SRW1500_SLOW_TIMER_INTSTATUS);
		NVIC_ClearPendingIRQ((IRQn_Type)DT_IRQN(SRW1500_SLOW_TIMER_NODE));

		slow_timer_start = UINT32_MAX;
		slow_timer_active = true;
		sys_write32(UINT32_MAX, SRW1500_SLOW_TIMER_BASE + SRW1500_SLOW_TIMER_RELOAD);
		sys_write32(slow_timer_start, SRW1500_SLOW_TIMER_BASE + SRW1500_SLOW_TIMER_VALUE);
		sys_write32(SRW1500_SLOW_TIMER_ENABLE,
		    SRW1500_SLOW_TIMER_BASE + SRW1500_SLOW_TIMER_CTRL);
	}
}

uint64_t z_sys_clock_lpm_exit(void)
{
	uint32_t remaining;
	uint32_t elapsed;

	if (!slow_timer_active) {
		return 0U;
	}

	/* Capture elapsed time before stopping the counter. */
	remaining = sys_read32(SRW1500_SLOW_TIMER_BASE + SRW1500_SLOW_TIMER_VALUE);
	/* Unsigned subtraction accounts for one down-counter wrap. */
	elapsed = slow_timer_start - remaining;

	sys_write32(0U, SRW1500_SLOW_TIMER_BASE + SRW1500_SLOW_TIMER_CTRL);
	sys_write32(SRW1500_SLOW_TIMER_INT_CLEAR,
		    SRW1500_SLOW_TIMER_BASE + SRW1500_SLOW_TIMER_INTSTATUS);
	NVIC_ClearPendingIRQ((IRQn_Type)DT_IRQN(SRW1500_SLOW_TIMER_NODE));
	slow_timer_active = false;

	return ((uint64_t)elapsed * USEC_PER_SEC) / SRW1500_SLOW_TIMER_FREQ;
}

static void notify_pm_state_entry(enum pm_state state,uint8_t substate)
{

}

static void notify_pm_state_exit(enum pm_state state,uint8_t substate)
{
	/* Dynamic full-retention wake requires the APP module to re-allow sleep. */
	if (state == PM_STATE_SUSPEND_TO_IDLE) {
		srw1500_set_sleep_ctrl(SRW1500_SLEEP_BLOCKER_APP, false);
	}
}

void pm_state_set(enum pm_state state, uint8_t substate_id)
{
	k_spinlock_key_t timer_key;
	int32_t timer_ticks;
	enum pm_state requested_state;

	if (state != PM_STATE_STANDBY && state != PM_STATE_SUSPEND_TO_IDLE &&
	    state != PM_STATE_SUSPEND_TO_RAM) {
		return;
	}
	srw1500_mcu_sw_status_set(false);
	requested_state = (enum pm_state)atomic_get(&requested_pm_state);
	/* Hand timekeeping to the non-interrupting slow counter only after device
	 * suspension succeeded. This stops SysTick before the CPU enters sleep.
	 */
	if (requested_state != PM_STATE_STANDBY) {
		timer_ticks = (idle_ticks == K_TICKS_FOREVER) ? INT32_MAX :
		      MAX(idle_ticks, 1);
		timer_key = sys_clock_lock();
		sys_clock_set_timeout(timer_ticks, true);
		sys_clock_unlock(timer_key);
	}
	/* Configure MCU pins as GPIOs before sleep to reduce I/O current,
	* then restore their saved pre-sleep configuration after wake-up
	* pm_resume_devices() function
	*/
	srw1500_pinmux_config_pre_sleep();
	enable_wake_irqs();
	configure_wake_gpio_inputs();
	config_clock_pre_sleep();

	if (requested_state != PM_STATE_SUSPEND_TO_IDLE) {
		sys_cache_data_flush_and_invd_all();
		sys_cache_instr_invd_all();
		sys_cache_data_disable();
		sys_cache_instr_disable();

		MEMSYSCTL->MSCR &= ~(MEMSYSCTL_MSCR_ICACTIVE_Msk | MEMSYSCTL_MSCR_DCACTIVE_Msk);
		__DSB();
		__ISB();
		ICB->CPPWR |= (1U << 20);
	}

	switch (state) {
	case PM_STATE_STANDBY:
		/* Dynamic standby (PPU dynamic ON policy); wake restarts the MCU. */
		PWRMODCTL->CPDLPSTATE = SRW1500_CPDLPSTATE_STANDBY_OR_MEM_RET;		
		set_ppu_policy(SRW1500_PPU_POLICY_ON);
		break;
	case PM_STATE_SUSPEND_TO_IDLE:
		/* Dynamic logic retention; WFI returns to this Zephyr context. */
		PWRMODCTL->CPDLPSTATE = SRW1500_CPDLPSTATE_LOGIC_RET;
		set_ppu_policy(SRW1500_PPU_POLICY_FULL_RET);
		break;
	case PM_STATE_SUSPEND_TO_RAM:
		/* Dynamic memory retention; the MCU wakes through reset. */
		PWRMODCTL->CPDLPSTATE = SRW1500_CPDLPSTATE_STANDBY_OR_MEM_RET;
		set_ppu_policy(SRW1500_PPU_POLICY_MEM_RET);
		break;
	default:
		/* it never reaches here but to avoid warning*/
		return;
	}

	__DSB();
	__ISB();
	SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;
	__DSB();
	__ISB();
	pm_state_prepared = true;

	/* SysTick is stopped by the system-timer low-power handoff. Clear an
	 * already-pending exception so it cannot run the direct PM resume path.
	 */
#ifdef SCB_ICSR_STTNS_Msk
	SCB->ICSR = (SCB->ICSR & SCB_ICSR_STTNS_Msk) | SCB_ICSR_PENDSTCLR_Msk;
#else
	SCB->ICSR = SCB_ICSR_PENDSTCLR_Msk;
#endif
	__DSB();
	__ISB();

	/* k_cpu_idle() atomically unlocks interrupts for configured external
	 * wake sources. The slow-clock counter has no interrupt enabled.
	 */
	k_cpu_idle();
}


void pm_state_exit_post_ops(enum pm_state state, uint8_t substate_id)
{
	if (pm_state_prepared) {
		SCB->SCR &= ~SCB_SCR_SLEEPDEEP_Msk;
		__DSB();
		__ISB();
		/*post sleep GPIO restoration is done in pm_resume_devices() function*/
		config_clock_post_sleep();
		pm_state_prepared = false;
		srw1500_mcu_sw_status_set(true);
	}

	irq_unlock(0);
}

const struct pm_state_info *pm_policy_next_state(uint8_t cpu, int32_t ticks)
{
	enum pm_state requested_state;

	ARG_UNUSED(cpu);
	idle_ticks = ticks;
	if (!mcu_can_sleep()) {
		return NULL;
	}
	/* disable interrupt*/
	(void)irq_lock();

	requested_state = (enum pm_state)atomic_get(&requested_pm_state);
	for (size_t i = 0; i < ARRAY_SIZE(cpu_states); i++) {
		if (cpu_states[i].state == requested_state) {
			return &cpu_states[i];
		}
	}

	return NULL;
}

static struct pm_notifier srw1500_pm_notifier = {
	.substate_entry = notify_pm_state_entry,
	.substate_exit  = notify_pm_state_exit,
	.report_substate = true,
};

static int srw1500_pm_init(void)
{
	const struct wakeup_config config = {
		.event_mask = wake_event_mask,
		.polarity_mask = wake_polarity_mask,
	};

	/* The slow-clock timer needs the LFRC oscillator while the MCU sleeps. */
	sys_set_bits(SRW1500_GBL_SEC_BASE + SRW1500_GBL_SEC_LFRCOSC_CTRL, BIT(0));

	configure_wake_gpio_inputs();
	configure_wakeup_power_delays();
	srw1500_configure_wakeup_src(&config);
	
	pm_notifier_register(&srw1500_pm_notifier);

#ifndef CONFIG_WIFI_SRW1500
	sys_write32(0x46a9,
		    SRW1500_GCI_BASE + SRW1500_GCI_LHL_MAIN_CONTROL);
#endif	
	return 0;
}
SYS_INIT(srw1500_pm_init, PRE_KERNEL_2, 0);
