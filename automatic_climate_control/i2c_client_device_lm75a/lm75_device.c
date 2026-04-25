#include <linux/module.h>
#include <linux/i2c.h>

#define I2C_BUS_NUMBER  1   // i2c-1
#define LM75_I2C_ADDR   0x48

static struct i2c_client *lm75_client;

/* Device info */
static struct i2c_board_info lm75_i2c_board_info = {
        .type = "mylm75a",
   	.addr = LM75_I2C_ADDR,
};

static int __init lm75_device_init(void)
{
    struct i2c_adapter *adapter;

    pr_info("LM75 Device: Init\n");

    /* Get I2C adapter */
    adapter = i2c_get_adapter(I2C_BUS_NUMBER);
    if (!adapter) {
        pr_err("LM75: Failed to get adapter\n");
        return -ENODEV;
    }

    /* Create I2C device */
    lm75_client = i2c_new_client_device(adapter, &lm75_i2c_board_info);
    if (!lm75_client) {
        pr_err("LM75: Failed to create device\n");
        i2c_put_adapter(adapter);
        return -ENODEV;
    }

    i2c_put_adapter(adapter);

    pr_info("LM75 Device created at addr 0x%x\n", LM75_I2C_ADDR);

    return 0;
}

static void __exit lm75_device_exit(void)
{
    pr_info("LM75 Device: Exit\n");

    if (lm75_client)
        i2c_unregister_device(lm75_client);
}

module_init(lm75_device_init);
module_exit(lm75_device_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Raja");
MODULE_DESCRIPTION("LM75 I2C Device (Legacy)");
