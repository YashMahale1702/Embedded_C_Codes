#include<linux/module.h>
#include<linux/init.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Yash");
MODULE_DESCRIPTION("My character device driver");


static struct file_operations fops = {.read = my_read, .write = my_write};
static int major;
static char *my_device_name = "my_cdev";

static int __init my_init(void){

    major = register_chrdev(0, my_device_name, &fops);
    if(major < 0){
        // Registration failed
        pr_err("Registration failed for device %s\n", my_device_name);
    }

    pr_info("Registration successful for device %s with Major number\n", my_device_name, major);


    return 0; // for success
}

static void __exit my_exit(void){
    unregister_chrdev(major, my_device_name);
    pr_info("Unregistered device %s\n", my_device_name);
}


module_init(my_init);
module_exit(my_exit)