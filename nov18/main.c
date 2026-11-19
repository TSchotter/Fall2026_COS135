#include <stdio.h>

int main(){
   int x = 0x12345678;
   printf("%d\n", x);

   // create in pointer and have it point to "x"
   int *ptr = &x;

   printf("%d\n", *ptr);


   // print the memory address location
   printf("Int pointer: 0x%X\n", ptr);

   ptr++;

   printf("Int pointer after increment: 0x%X\n", ptr);

   // void pointer with no information about how big the memory is
   // It's just a memory address.
   void *y = &x;

   printf("Void pointer: 0x%X\n", y);
   ptr = (int*)(y);
   
   printf("Void pointer after increment: 0x%X\n", ++ptr);

   double num = (double)5/2; // typecast to double

   x = 3.2; //only 3 gets stored
   double z = 3.2;
   y = &z;

   printf(" double value: %f\n", *(double*)(y));

   y = &x;
   *(int*)(y) = 10;

   printf(" int value: %d\n", *(int*)(y));
   return 0;
}
