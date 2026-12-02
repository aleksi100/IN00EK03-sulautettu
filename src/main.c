/*
 * Author: Aleksi Eskola
 *
 *
 * Viikkotehtävä changelog ja pistetavoitteet
 * Viikko 2: Toteutin tehtävän kahden pisteen edestä.
 * Viikko 3: Toteutin tehtävän kolmen pisteen edestä.
 *
 *
 *
 *
 * */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/uart.h>
#include <stdlib.h>

// Käytetään defineä sillä pääte voi olla eri riippuen käyttöjärjestelmästä.
#define TERMINATION_CHAR '\n'
#define STORED_SEQ_MAX   10

// Led pin configurations
static const struct gpio_dt_spec red = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
static const struct gpio_dt_spec green = GPIO_DT_SPEC_GET(DT_ALIAS(led1), gpios);
static const struct gpio_dt_spec blue = GPIO_DT_SPEC_GET(DT_ALIAS(led2), gpios);

// Alustetaan kaikki prosessit
#define STACKSIZE 500
#define PRIORITY  5
void red_led_task(void *, void *, void *);
void green_led_task(void *, void *, void *);
void yellow_led_task(void *, void *, void *);
void blue_led_task(void *, void *, void *);

static void dispatcher_task(void *unused1, void *unused2, void *unused3);
static void uart_task(void *unused1, void *unused2, void *unused3);

K_THREAD_DEFINE(red_thread, STACKSIZE, red_led_task, NULL, NULL, NULL, PRIORITY, 0, 0);
K_THREAD_DEFINE(green_thread, STACKSIZE, green_led_task, NULL, NULL, NULL, PRIORITY, 0, 0);
K_THREAD_DEFINE(blue_thread, STACKSIZE, blue_led_task, NULL, NULL, NULL, PRIORITY, 0, 0);
K_THREAD_DEFINE(yellow_thread, STACKSIZE, yellow_led_task, NULL, NULL, NULL, PRIORITY, 0, 0);

K_THREAD_DEFINE(dis_thread, STACKSIZE, dispatcher_task, NULL, NULL, NULL, PRIORITY, 0, 0);
K_THREAD_DEFINE(uart_thread, STACKSIZE, uart_task, NULL, NULL, NULL, PRIORITY, 0, 0);

#define UART_DEVICE_NODE DT_CHOSEN(zephyr_shell_uart)
static const struct device *const uart_dev = DEVICE_DT_GET(UART_DEVICE_NODE);

// Create dispatcher FIFO buffer
K_FIFO_DEFINE(dispatcher_fifo);

// Värien komentoputki
K_FIFO_DEFINE(color_cmd_fifo);

// VÄrien hallintasignaalit
K_MUTEX_DEFINE(thread_mutex);
K_SEM_DEFINE(red_signal, 0, 1);
K_SEM_DEFINE(green_signal, 0, 1);
K_SEM_DEFINE(yellow_signal, 0, 1);
K_SEM_DEFINE(led_ready_signal, 0, 1);

// FIfo rakenne uart datan siirto vastaanotosta käsittelijä taskille.
struct data_t {
    void *fifo_reserved;
    char msg[20];
};

struct color_command_t {
    void *fifo_reserved;
    char color;
    int duration;
};

// Puskuri värien toistoa varten
struct color_command_t stored_seq_cmds[STORED_SEQ_MAX];

int init_led();
int init_button();
int init_uart();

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

int main(void)
{
    int ret = init_button();
    if (ret < 0) {
        return 0;
    }
    init_led();

    return 0;
}
int init_uart(void)
{
    // UART initialization
    if (!device_is_ready(uart_dev)) {
        return 1;
    }
    return 0;
}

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

        // Odotetaan signaalia
        k_sem_take(&red_signal, K_FOREVER);

        // Haetaan data
        struct color_command_t *cmd = k_fifo_get(&color_cmd_fifo, K_FOREVER);
        // Tehdään datan mukainen toiminta
        gpio_pin_set_dt(&red, 1);
        k_msleep(cmd->duration);
        gpio_pin_set_dt(&red, 0);

        k_free(cmd);

        // Lähetetään ready signaali
        k_sem_give(&led_ready_signal);
    }
}
void yellow_led_task(void *, void *, void *)
{

    while (true) {
        // Odotetaan signaalia
        k_sem_take(&yellow_signal, K_FOREVER);

        // Haetaan data
        struct color_command_t *cmd = k_fifo_get(&color_cmd_fifo, K_FOREVER);
        // Tehdään datan mukainen toiminta
        gpio_pin_set_dt(&red, 1);
        gpio_pin_set_dt(&green, 1);
        k_msleep(cmd->duration);
        gpio_pin_set_dt(&red, 0);
        gpio_pin_set_dt(&green, 0);

        k_free(cmd);

        // Lähetetään ready signaali
        k_sem_give(&led_ready_signal);
    }
}
void green_led_task(void *, void *, void *)
{

    printk("Green led thread started\n");
    while (true) {
        // Odotetaan signaalia
        k_sem_take(&green_signal, K_FOREVER);

        // Haetaan data
        struct color_command_t *cmd = k_fifo_get(&color_cmd_fifo, K_FOREVER);
        // Tehdään datan mukainen toiminta
        gpio_pin_set_dt(&green, 1);
        k_msleep(cmd->duration);
        gpio_pin_set_dt(&green, 0);

        k_free(cmd);

        // Lähetetään ready signaali
        k_sem_give(&led_ready_signal);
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
/********************
 * UART task
 */
static void uart_task(void *unused1, void *unused2, void *unused3)
{
    // Received character from UART
    char rc = 0;
    // Message from UART
    char uart_msg[20];
    memset(uart_msg, 0, 20);
    int uart_msg_cnt = 0;

    while (true) {
        // Ask UART if data available
        if (uart_poll_in(uart_dev, &rc) == 0) {
            printk("Received: %i\n", rc);
            // If character is not newline, add to UART message buffer
            if (rc != TERMINATION_CHAR) {
                uart_msg[uart_msg_cnt] = rc;
                uart_msg_cnt++;
                // Character is newline, copy dispatcher data and put to FIFO buffer
            } else {
                printk("UART msg: %s\n", uart_msg);

                struct data_t *buf = k_malloc(sizeof(struct data_t));
                if (buf == NULL) {
                    return;
                }
                memcpy(buf->msg, uart_msg, 20);

                k_fifo_put(&dispatcher_fifo, buf);

                uart_msg_cnt = 0;
                memset(uart_msg, 0, 20);
            }
        }
        k_msleep(10);
    }
    return 0;
}

struct color_command_t *parse_uart(char *buff)
{

    printk("Parsing: %s\n", buff);
    char color = buff[0];

    int time = atoi(buff + 2);
    printk("Data: %c %d\n", color, time);
    // Send the parsed color information to tasks using fifo

    struct color_command_t *color_cmd = k_malloc(sizeof(struct color_command_t));
    if (color_cmd == NULL) {
        return;
    }

    color_cmd->color = color;
    color_cmd->duration = time;

    return color_cmd;
}

void send_color_to_led(struct color_command_t *color_cmd)
{
    // Lähetetään data yleiseen fifo putkeen
    k_fifo_put(&color_cmd_fifo, color_cmd);

    // Annteaan oikealle värille signaali
    switch (color_cmd->color) {
    case 'R':
        k_sem_give(&red_signal);
        break;
    case 'G':
        k_sem_give(&green_signal);
        break;
    case 'Y':
        k_sem_give(&yellow_signal);
        break;
    default:
        // Not supported color
    }

    // Odotetaan signaalia kun ledi on valmis
    k_sem_take(&led_ready_signal, K_FOREVER);
}
static void dispatcher_task(void *unused1, void *unused2, void *unused3)
{
    int repeating = 0;
    int seq_count = 0;
    int seq_index = 0;
    while (true) {
        struct data_t *rec_item = k_fifo_get(&dispatcher_fifo, K_NO_WAIT);

        if (rec_item != NULL) {
            // Skenaatio A: Dataa saapuu sarjaporttia pitkin
            char sequence[20];
            memcpy(sequence, rec_item->msg, 20);
            k_free(rec_item);

            struct color_command_t *color_cmd = parse_uart(sequence);

            // Skenaario A1 repeat on päällä ->
            //      Lopeta repeat
            //      Tyhjennä tallennettu puskuri
            //      Tallenna uusi väri puskuriin ja lähetä se ledille
            //      DONE
            //
            // Skenaario A2 repeat ei ole päällä ja komento on repeat.
            //      Jos puskurissa on edes yksi komento niin laita repeat päälle
            //      DONE
            //
            // Skenaario A3: Repeat ei ole päällä ja komento on väri
            //      Tallenna uusi väri puskuriin ja lähetä se ledille
            //      DONE
            //

            if (repeating == 1) {
                // Skenaatio A1
                repeating = 0;
                seq_count = 0;
                seq_index = 0;

                memcpy(&stored_seq_cmds[seq_count++], color_cmd, sizeof(struct color_command_t));
                send_color_to_led(color_cmd);
            }

            else if (repeating == 0 && color_cmd->color == 'T') {
                // Skenaario A2
                if (seq_count > 0) {
                    k_free(color_cmd);
                    repeating = 1;
                }
            } else if (repeating == 0 && color_cmd->color != 'T') {
                // Skenaario A3
                memcpy(&stored_seq_cmds[seq_count++], color_cmd, sizeof(struct color_command_t));
                send_color_to_led(color_cmd);
            }
        }

        // Skenaario B: Uutta dataa ei ollut joten tehdään tarvittaessa repeat tai odotetaan lisää
        // dataa. Jos repeat on päällä niin toista sekvenssin seuraavan indexi ja kasvata indexiä.
        if (repeating == 1) {
            struct color_command_t *cmd = k_malloc(sizeof(struct color_command_t));
            memcpy(cmd, &stored_seq_cmds[seq_index], sizeof(struct color_command_t));
            send_color_to_led(cmd);
            seq_index = (seq_index + 1) % seq_count;
        }

        k_msleep(5);
    }
}
