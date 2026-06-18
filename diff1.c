//checks whether given two files are same or not

#include<stdio.h>
#include<stdlib.h>

int file_size(FILE *ipf){
	fseek(ipf,0,SEEK_END);
	int k = ftell(ipf);
return k;
}

void main(int count, char *vector[]){
	
	FILE *ipf1 = fopen(vector[1],"rb"); 
	FILE *ipf2 = fopen(vector[2],"rb"); 

	unsigned char c1, c2;
	int j = 0;
	j = file_size(ipf1);
	fseek(ipf1,0,SEEK_SET);
	if(j == file_size(ipf2)){
		fseek(ipf2,0,SEEK_SET);
		int i = 0;
		while(i < j){
			fread(&c1,1,1,ipf1);
			fread(&c2,1,1,ipf2);
			if(c1 == c2){
				i++;
			}
			else{
				printf("RESULT : mismatch at %d byte\n",ftell(ipf1));
				return;
			}
		}
		printf("RESULT : It's same\n");
	}

}
