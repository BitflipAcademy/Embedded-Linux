#include <linux/module.h>
#include <linux/i2c.h>

/* LM75 register */
#define LM75_TEMP_REG  0x00

static struct class *lm75_class;
static struct device *lm75_dev;

static ssize_t temp_show(struct device *dev,
                         struct device_attribute *attr,
                         char *buf)
{
    struct i2c_client *client = dev_get_drvdata(dev);
    int raw;
    int temp;
    s16 val;

    raw = i2c_smbus_read_word_data(client, LM75_TEMP_REG);
    if (raw < 0)
        return sprintf(buf, "error\n");

    val = swab16(raw);
    val >>= 7;

    temp = val * 500;

    return sprintf(buf, "%d\n", temp);
}

static DEVICE_ATTR_RO(temp);

/* Probe function */
static int lm75_probe(struct i2c_client *client)
{
    int ret;

    pr_info("LM75: Probe called\n");

    lm75_dev = device_create(lm75_class, NULL, 0, NULL, "lm75_0");
    if (IS_ERR(lm75_dev)) {
        pr_err("Failed to create device\n");
        return PTR_ERR(lm75_dev);
    }

    dev_set_drvdata(lm75_dev, client);

    ret = device_create_file(lm75_dev, &dev_attr_temp);
    if (ret) {
        pr_err("Failed to create device file\n");
        device_destroy(lm75_class, 0);
        return ret;
    }

    pr_info("LM75: Device initialized\n");
    return 0;
}

/* Remove function */
static void lm75_remove(struct i2c_client *client)
{
    device_remove_file(lm75_dev, &dev_attr_temp);
    device_destroy(lm75_class, 0);
    pr_info("LM75: Remove called\n");
}

/* Device Tree match table */
static const struct of_device_id lm75_of_match[] = {
    { .compatible = "my,mylm75a" },
    { }
};
MODULE_DEVICE_TABLE(of, lm75_of_match);

/* I2C device id table */
static const struct i2c_device_id lm75_id[] = {
    { "lm75a", 0 },
    { }
};
MODULE_DEVICE_TABLE(i2c, lm75_id);

/* I2C driver structure */
static struct i2c_driver lm75_driver = {
    .driver = {
        .name = "lm75_driver",
        .of_match_table = lm75_of_match,
    },
    .probe = lm75_probe,
    .remove = lm75_remove,
    .id_table = lm75_id,
};

/* Register driver */
static int __init lm75_init(void)
{
    int ret;

    pr_info("LM75: Driver init\n");

    /* create class under sysfs */
    lm75_class = class_create("lm75");
    if (IS_ERR(lm75_class)) {
        pr_err("Failed to create class\n");
        return PTR_ERR(lm75_class);
    }

    /* add driver to i2c bus subsystem */
    ret = i2c_add_driver(&lm75_driver);
    if (ret) {
        pr_err("Failed to add driver to i2c subsystem\n");
        class_destroy(lm75_class);   // IMPORTANT cleanup
        return ret;
    }

    return 0;
}

/*exit driver*/
static void __exit lm75_exit(void)
{
    pr_info("LM75: Driver exit\n");
    i2c_del_driver(&lm75_driver);
    class_destroy(lm75_class);
}

module_init(lm75_init);
module_exit(lm75_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Raja");
MODULE_DESCRIPTION("LM75 I2C Client Driver");
