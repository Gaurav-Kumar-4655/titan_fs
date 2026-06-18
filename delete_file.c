//deletes file from tar file

// for output :
// ./a.out name_of_tar file_to_be_deleted


 
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

void main(int count, char *vector[]){
	FILE *tfp = fopen(vector[1],"rb+");
	int i=0, n=0;
	fread(&n,4,1,tfp);//read file count
	while(i<n){
		int k = 0;
		fread(&k,4,1,tfp);//read name size
		unsigned char *c = malloc(sizeof(char)*k);//creating k size arr c
		fread(c,k,1,tfp);//read file name
		unsigned char s;
		fread(&s,1,1,tfp);//read status of the file
		if(strcmp(vector[2],c) == 0){
			if(s == 'e'){
				s = 'd';
				fseek(tfp,(ftell(tfp)-1),SEEK_SET);//ek byte peechhe 
				fwrite(&s,1,1,tfp);//changing status
				printf("file %s is deleted\n",vector[2]);
			}
			else if(s == 'd'){
				printf("file %s already deleted\n",vector[2]);
			
			}
		}
		int  j = 0;
		fread(&j,4,1,tfp);//read file size
		fseek(tfp,j,SEEK_CUR);//jumped to the end
		free(c);
		i = i + 1;
	}
	fclose(tfp);
}
