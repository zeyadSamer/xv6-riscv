#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"


int main(int argc , char* argv[]){

 int pid;
 int k, nprocess=10;
 int z,steps= 1000000;
 char buffer_src[1024],buffer_dest[1024];

 for(k=0;k<nprocess;k++){

   pid=fork();
  if(pid<0){
    printf("%d failed in fork!\n",getpid());
    exit(1);
  }else if(pid==0){

   printf ("[pid = %d] created\n",getpid());
   for(z=0;z<steps;z++){
	memmove(buffer_dest,buffer_src,1024);
        memmove(buffer_src,buffer_dest,1024);
	}
   exit(0);

   }
}

 for(k=0;k<nprocess;k++){
  pid=wait(0);

 printf("[pid = %d] terminated \n",pid);


}


exit(0);


}

