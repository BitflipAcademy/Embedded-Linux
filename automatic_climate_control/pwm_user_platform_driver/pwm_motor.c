#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/pwm.h>

static struct class *motor_class;
static struct device *motor_dev;
static struct pwm_device *pwm_dev;

static unsigned int period_ns = 1000000;  // 1 kHz

static ssize_t enable_store(struct device *dev,
                           struct device_attribute *attr,
                           const char *buf, size_t count)
{
    int val;
    int ret;

    if (kstrtoint(buf, 10, &val))
        return -EINVAL;

    if (val == 1) {
        /* default 50% duty */
        unsigned int duty_ns = period_ns / 2;

        ret = pwm_config(pwm_dev, duty_ns, period_ns);
        if (ret) {
            pr_err("PWM config failed\n");
            return ret;
        }

        ret = pwm_enable(pwm_dev);
        if (ret) {
            pr_err("PWM enable failed\n");
            return ret;
        }

        pr_info("PWM enabled\n");


    } else if (val == 0) {
        pwm_disable(pwm_dev);
        pr_info("PWM disabled\n");
    } else {
        return -EINVAL;
    }

    return count;
}

static DEVICE_ATTR_WO(enable);


static ssize_t duty_store(struct device *dev,
                          struct device_attribute *attr,
                          const char *buf, size_t count)
{
    int percent;
    int ret;
    unsigned int duty_ns;

    if (kstrtoint(buf, 10, &percent))
        return -EINVAL;

    if (percent < 0 || percent > 100)
        return -EINVAL;

    duty_ns = (period_ns * percent) / 100;

    ret = pwm_config(pwm_dev, duty_ns, period_ns);
    if (ret) {
        pr_err("PWM duty update failed\n");
        return ret;
    }

    pr_info("PWM duty set to %d%%\n", percent);

    return count;
}

static DEVICE_ATTR_WO(duty);

static int pwm_motor_probe(struct platform_device *pdev)
{
    int ret;

    pr_info("PWM Motor: Probe called\n");

    pwm_dev = devm_pwm_get(&pdev->dev,NULL);
    if (IS_ERR(pwm_dev)) {
        pr_err("Failed to get PWM\n");
        return PTR_ERR(pwm_dev);
    }

    /* 1 kHz, 50% duty */
    ret = pwm_config(pwm_dev, 500000, 1000000);
    if (ret) {
        pr_err("PWM config failed\n");
        return ret;
    }

   // ret = pwm_enable(pwm_dev);
   // if (ret) {
     //   pr_err("PWM enable failed\n");
       // return ret;
   // }

    pr_info("PWM configured to 50 percent duty cycle\n");

    /* create class */
    motor_class = class_create("pwm_motor");
    if (IS_ERR(motor_class))
        return PTR_ERR(motor_class);

    /* create device */
    motor_dev = device_create(motor_class, NULL, 0, NULL, "motor0");
    if (IS_ERR(motor_dev)) {
        class_destroy(motor_class);
        return PTR_ERR(motor_dev);
    }

    /* create sysfs file */
    ret = device_create_file(motor_dev, &dev_attr_enable);
    if (ret) {
        pr_err("Failed to create sysfs file\n");
        device_remove_file(motor_dev, &dev_attr_enable);
        device_destroy(motor_class, 0);
        class_destroy(motor_class);
        return ret;
     }

    ret = device_create_file(motor_dev, &dev_attr_duty);
    if (ret) {
        pr_err("Failed to create duty sysfs\n");
        device_remove_file(motor_dev, &dev_attr_enable);
        device_destroy(motor_class, 0);
        class_destroy(motor_class);
        return ret;
    }
   return 0;
}

static void pwm_motor_remove(struct platform_device *pdev)
{
    pwm_disable(pwm_dev);

    device_remove_file(motor_dev, &dev_attr_enable);
    device_remove_file(motor_dev, &dev_attr_duty);

    device_destroy(motor_class, 0);
    class_destroy(motor_class);

    pr_info("PWM Motor: Remove called\n");
}

static const struct of_device_id pwm_motor_of_match[] = {
    { .compatible = "my,pwm-motor" },
    { }
};
MODULE_DEVICE_TABLE(of, pwm_motor_of_match);

static struct platform_driver pwm_motor_driver = {
    .probe = pwm_motor_probe,
    .remove = pwm_motor_remove,
    .driver = {
        .name = "pwm_motor",
        .of_match_table = pwm_motor_of_match,
    },
};

static int __init pwm_motor_init(void)
{
    pr_info("PWM Motor: Driver init\n");
    platform_driver_register(&pwm_motor_driver);

     return 0;

}

static void __exit pwm_motor_exit(void)
{
    pr_info("PWM Motor: Driver exit\n");
    platform_driver_unregister(&pwm_motor_driver);

    //return 0;
}

module_init(pwm_motor_init);
module_exit(pwm_motor_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Raja");
MODULE_DESCRIPTION("PWM Motor Driver");
