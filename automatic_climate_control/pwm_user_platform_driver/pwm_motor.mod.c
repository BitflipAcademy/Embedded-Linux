#include <linux/module.h>
#include <linux/export-internal.h>
#include <linux/compiler.h>

MODULE_INFO(name, KBUILD_MODNAME);

__visible struct module __this_module
__section(".gnu.linkonce.this_module") = {
	.name = KBUILD_MODNAME,
	.init = init_module,
#ifdef CONFIG_MODULE_UNLOAD
	.exit = cleanup_module,
#endif
	.arch = MODULE_ARCH_INIT,
};



static const struct modversion_info ____versions[]
__used __section("__versions") = {
	{ 0xb1ad28e0, "__gnu_mcount_nc" },
	{ 0x92997ed8, "_printk" },
	{ 0xe35b87e3, "__platform_driver_register" },
	{ 0xefd6cf06, "__aeabi_unwind_cpp_pr0" },
	{ 0xcda45ddb, "devm_pwm_get" },
	{ 0xff97ca52, "pwm_apply_might_sleep" },
	{ 0xf795a77a, "class_create" },
	{ 0xc5e82207, "device_create" },
	{ 0x7057799f, "class_destroy" },
	{ 0x585d7c06, "device_create_file" },
	{ 0x7c244b0d, "device_remove_file" },
	{ 0x46a6720f, "device_destroy" },
	{ 0xf0fdf6cb, "__stack_chk_fail" },
	{ 0xd187f3e0, "platform_driver_unregister" },
	{ 0x8c8569cb, "kstrtoint" },
	{ 0xf1ce2f51, "module_layout" },
};

MODULE_INFO(depends, "");

MODULE_ALIAS("of:N*T*Cmy,pwm-motor");
MODULE_ALIAS("of:N*T*Cmy,pwm-motorC*");

MODULE_INFO(srcversion, "08F367989AF5A4F5E765650");
