// returns the list of files existing in the tar

// for output :
//  ./a.out tar_file_name

#include<stdio.h>
#include<stdlib.h>

void main(int count, char *vector[]){
	FILE *tfp = fopen(vector[1],"rb");
	int n=0, i=0;
	fread(&n,4,1,tfp); //count of files
	while(i<n){
		int k = 0;
		fread(&k,4,1,tfp); //size of name
		unsigned char *c = malloc(sizeof(char)*k);
		fread(c,k,1,tfp); //name of file
		unsigned char s;
		fread(&s,1,1,tfp); //status of the file
		int j = 0;
		fread(&j,4,1,tfp); //size of file
		if(s == 'e'){
			printf("%s\n",c); //printed file name
			fseek(tfp,j,SEEK_CUR);//jumped to the end
		}
		else if(s == 'd'){
			fseek(tfp,j,SEEK_CUR);//jumped to the end
		}
		else{
			printf("couldn't read status\n");
		}
		i = i + 1; //moved to next file
		free(c);
	}
	fclose(tfp);
}
