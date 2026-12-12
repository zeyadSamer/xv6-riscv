#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char* argv[]){

 if(argc== 3 && strcmp(argv[1],"?")==0){
   printf("Usage: subtract num1 num2");
   exit(0);
  }
 if(argc !=3 )
{
  printf("you can only subtract two numbers \n");
  exit(0);
}
int num1 = atoi(argv[1]);
int num2 = atoi(argv[2]);
int diff = num1 - num2;

printf("The difference is %d",diff);
exit(0);

}
