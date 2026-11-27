/*
 * Author: Aleksi Eskola
 *
 *
 * Viikkotehtävä changelog ja pistetavoitteet
 * Viikko 2: Toteutin tehtävän kahden pisteen edestä.
 *
 *
 *
 *
 * */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>

// Led pin configurations
static const struct gpio_dt_spec red = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
static const struct gpio_dt_spec green = GPIO_DT_SPEC_GET(DT_ALIAS(led1), gpios);
static const struct gpio_dt_spec blue = GPIO_DT_SPEC_GET(DT_ALIAS(led2), gpios);

// Red led thread initialization
#define STACKSIZE 500
#define PRIORITY  5
void red_led_task(void *, void *, void *);
void green_led_task(void *, void *, void *);
void yellow_led_task(void *, void *, void *);
void blue_led_task(void *, void *, void *);
K_THREAD_DEFINE(red_thread, STACKSIZE, red_led_task, NULL, NULL, NULL, PRIORITY, 0, 0);
K_THREAD_DEFINE(green_thread, STACKSIZE, green_led_task, NULL, NULL, NULL, PRIORITY, 0, 0);
K_THREAD_DEFINE(yellow_thread, STACKSIZE, yellow_led_task, NULL, NULL, NULL, PRIORITY, 0, 0);
K_THREAD_DEFINE(blue_thread, STACKSIZE, blue_led_task, NULL, NULL, NULL, PRIORITY, 0, 0);

int init_led();
int init_button();

#define STATE_RED    0
#define STATE_YELLOW 1
#define STATE_GREEN  2
#define STATE_PAUSED 4
volatile int led_state = STATE_RED;

// Configure buttons
#define BUTTON_0 DT_ALIAS(sw0)
// #define BUTTON_1 DT_ALIAS(sw1)
static const struct gpio_dt_spec button_0 = GPIO_DT_SPEC_GET_OR(BUTTON_0, gpios, {0});
static struct gpio_callback button_0_data;

// Button interrupt handler
void button_0_handler(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
{
    volatile static int prev_state;
    printk("Button pressed\n");

    if (led_state == STATE_PAUSED) {
        led_state = prev_state;
    } else {
        prev_state = led_state;
        led_state = STATE_PAUSED;
    }
}

// Main program
int main(void)
{
    int ret = init_button();
    if (ret < 0) {
        return 0;
    }
    init_led();

    return 0;
}

// Button initialization
int init_button()
{

    int ret;
    if (!gpio_is_ready_dt(&button_0)) {
        printk("Error: button 0 is not ready\n");
        return -1;
    }

    ret = gpio_pin_configure_dt(&button_0, GPIO_INPUT);
    if (ret != 0) {
        printk("Error: failed to configure pin\n");
        return -1;
    }

    ret = gpio_pin_interrupt_configure_dt(&button_0, GPIO_INT_EDGE_TO_ACTIVE);
    if (ret != 0) {
        printk("Error: failed to configure interrupt on pin\n");
        return -1;
    }

    gpio_init_callback(&button_0_data, button_0_handler, BIT(button_0.pin));
    gpio_add_callback(button_0.port, &button_0_data);
    printk("Set up button 0 ok\n");

    return 0;
}

// Initialize leds
int init_led()
{

    // Led pin initialization
    int ret = gpio_pin_configure_dt(&red, GPIO_OUTPUT_ACTIVE);
    if (ret < 0) {
        printk("Error: Led configure failed\n");
        return ret;
    }
    ret = gpio_pin_configure_dt(&green, GPIO_OUTPUT_ACTIVE);
    if (ret < 0) {
        printk("Error: Led configure failed\n");
        return ret;
    }
    ret = gpio_pin_configure_dt(&blue, GPIO_OUTPUT_ACTIVE);
    if (ret < 0) {
        printk("Error: Led configure failed\n");
        return ret;
    }
    // set led off
    gpio_pin_set_dt(&red, 0);
    gpio_pin_set_dt(&green, 0);
    gpio_pin_set_dt(&blue, 0);

    printk("Led initialized ok\n");

    return 0;
}

void red_led_task(void *, void *, void *)
{

    printk("Red led thread started\n");
    while (true) {
        if (led_state == STATE_RED) {
            gpio_pin_set_dt(&red, 1);

            k_msleep(1000);

            if (led_state != STATE_PAUSED) {
                gpio_pin_set_dt(&red, 0);
                led_state = STATE_YELLOW;
            }
        }

        // Anneteaan muille taskeille mahdollisuus ottaa suoritus.
        k_msleep(5);
    }
}
void yellow_led_task(void *, void *, void *)
{

    while (true) {
        if (led_state == STATE_YELLOW) {
            gpio_pin_set_dt(&green, 1);
            gpio_pin_set_dt(&red, 1);

            k_msleep(1000);

            if (led_state != STATE_PAUSED) {
                gpio_pin_set_dt(&green, 0);
                gpio_pin_set_dt(&red, 0);

                led_state = STATE_GREEN;
            }
        }
        // Anneteaan muille taskeille mahdollisuus ottaa suoritus.
        k_msleep(5);
    }
}
void green_led_task(void *, void *, void *)
{

    printk("Green led thread started\n");
    while (true) {
        if (led_state == STATE_GREEN) {
            gpio_pin_set_dt(&green, 1);

            k_msleep(1000);

            if (led_state != STATE_PAUSED) {
                gpio_pin_set_dt(&green, 0);

                led_state = STATE_RED;
            }
        }
        // Anneteaan muille taskeille mahdollisuus ottaa suoritus.
        k_msleep(5);
    }
}
void blue_led_task(void *, void *, void *)
{

    printk("Blue led thread started\n");
    while (true) {

        // Enmpty for now (we dont need this for the traffic lights)
        // Anneteaan muille taskeille mahdollisuus ottaa suoritus.
        k_msleep(5);
    }
}
