#include <unistd.h>

char register_name[];
char apply_register[];

void fn_start(){
    printk(KERN_INFO "Hello To, KixOs <[]>");
    
}

int main(void) {
  fn_start();
}
