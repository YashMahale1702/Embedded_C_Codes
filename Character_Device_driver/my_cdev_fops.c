#include<linux/module.h>
#include<linux/init.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Yash");
MODULE_DESCRIPTION("My character device driver");


static struct file_operations fops = {
    .read = my_read, 
    .write = my_write,
    .open = my_open,
    .release = my_release
};
static int major;
static char *my_device = "my_cdev";
static dev_t device_number;
static struct cdev my_cdev;
const struct class *my_class;

ssize_t my_read(struct file *, char __user *, size_t, loff_t *){
    // this will read from Kernel to User
    // copy_to_user()
}

ssize_t my_write(struct file *, const char __user *, size_t, loff_t *){
    // this will write to Kernel from User
    // copy_from_user()
}

int my_open(struct inode *pInode, struct file *pFile){
    pr_info("%s : my open called, Major : %d Minor %d\n", my_device, imajor(pInode), iminor(pInode));

    pr_info("%s : file->f_pos : %lld\n", my_device, pFile->f_pos);
    pr_info("%s : file->f_mode : 0x%x\n", my_device, pFile->f_mode);

    return 0;
}

int my_release(struct inode *pInode, struct file *pFile){
    pr_info("%s : my release called, Major : %d Minor %d\n", my_device, imajor(pInode), iminor(pInode));

    return 0;
}

static int __init my_init(void){

    int BaseMinor = 0, status;

    // Register a Device, mapping of the Major number to file operations
    status = alloc_chrdev_region(&device_number, BaseMinor,MINORMASK + 1, my_device);
    if(status){
        // Registration failed
        pr_err("%s : Registration failed.\n", my_device);
    }

    cdev_init(&my_cdev, &fops);
    my_cdev.owner = THIS_MODULE;

    // add the device into the kernel with the major, minor and fops
    status = cdev_add(&my_cdev, device_number, MINORMASK + 1);
    if(status){
        pr_err("%s : Error adding the Device node\n", my_device);
        // unregister the device
       goto free_device_nr;
    }

    
    // Create the devive node
    my_class = class_create("my_class");
    if(!my_class){
        pr_err("%s : Could not create the class\n", my_device);
        status = ENOMEM;
        // unregister the device and delete the device mapping
        goto delete_cdev;
    }
    
    if(!device_create(my_class,NULL, device_number,NULL, "my_cdev%d", 0)){
        pr_err("%s : could not create my_cdev0 at /dev");
        status = ENOMEM;
        goto delete_class;
    }

    pr_info("%s : Registration successful with Major number %s & Minor %s\n", my_device, MAJOR(device_number), MINOR(device_number));
    pr_info("%s : created device number under /sys/class/my_class\n", my_device);
    pr_info("%s : created device node at /dev/my_cdev0\n", my_device);
    return 0; // for success


delete_class:
    class_destroy(my_class);


delete_cdev:
    cdev_del(&my_cdev);


free_device_nr:
    unregister_chrdev_region(device_number, MINORMASK + 1);
    return status;

}

static void __exit my_exit(void){
    device_destroy(my_class, device_number);
    class_destroy(my_class);
    cdev_del(&my_cdev);
    unregister_chrdev_region(device_number, MINORMASK + 1);
    pr_info("Unregistered device %s\n", my_device);
}


module_init(my_init);
module_exit(my_exit)