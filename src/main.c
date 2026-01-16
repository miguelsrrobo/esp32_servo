#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>

#define SERVO_PIN 5
#define SERVO_PERIOD_US 20000

const struct device *gpio;

void generate_servo_pulse(int pulse_width_us)
{
	gpio_pin_set(gpio, SERVO_PIN, 1);
	k_sleep(K_USEC(pulse_width_us));
	gpio_pin_set(gpio, SERVO_PIN, 0);

	int remaining_time = SERVO_PERIOD_US - pulse_width_us;
	if (remaining_time > 0) {
		k_sleep(K_USEC(remaining_time));
	}
}

void set_servo_angle(int angle)
{
	int pulse_width = 700 + (angle * (2300 - 700)) / 180;
	printk("Pulse: %d us\n", pulse_width);

	/* Envia vários pulsos para garantir movimento */
	for (int i = 0; i < 50; i++) {
		generate_servo_pulse(pulse_width);
	}
}

int main(void)
{
	gpio = DEVICE_DT_GET(DT_NODELABEL(gpio0));

	if (!device_is_ready(gpio)) {
		printk("GPIO not ready\n");
		return 0;
	}

	gpio_pin_configure(gpio, SERVO_PIN, GPIO_OUTPUT_INACTIVE);

	while (1) {
		set_servo_angle(0);
		k_sleep(K_SECONDS(2));

		set_servo_angle(90);
		k_sleep(K_SECONDS(2));
	}
}
