#include<stdio.h>
#include<stdbool.h>
int main(){
int Num,i;
bool isPrime=true;
printf("Enter a number: ");
scanf("%d",&Num);
if(Num<=1){
isPrime= false;
}
else{
for(i=2;i<Num/2;i++){
if(Num%i==0){
isPrime=false;
break;
}
}
}
if(isPrime){
printf("%d is a prime number\n",Num);
}
else{
printf("%d is not a prime number\n",Num);
}
return 0;
}


