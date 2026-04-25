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
	{ 0x7c244b0d, "device_remove_file" },
	{ 0x46a6720f, "device_destroy" },
	{ 0x92997ed8, "_printk" },
	{ 0xefd6cf06, "__aeabi_unwind_cpp_pr0" },
	{ 0xf795a77a, "class_create" },
	{ 0xd0f8a70f, "i2c_register_driver" },
	{ 0x7057799f, "class_destroy" },
	{ 0xc5e82207, "device_create" },
	{ 0x585d7c06, "device_create_file" },
	{ 0x1363084f, "i2c_del_driver" },
	{ 0x48ae129a, "i2c_smbus_read_word_data" },
	{ 0x3c3ff9fd, "sprintf" },
	{ 0xf1ce2f51, "module_layout" },
};

MODULE_INFO(depends, "");

MODULE_ALIAS("i2c:lm75a");
MODULE_ALIAS("of:N*T*Cmy,mylm75a");
MODULE_ALIAS("of:N*T*Cmy,mylm75aC*");

MODULE_INFO(srcversion, "C55A6A064C3DFA219F934CF");
