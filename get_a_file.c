// gets any specified file from the tar

// for output :
//  ./a.out tar_file_name file_to_be_extracted



#include<stdio.h>
#include<stdlib.h>
#include<string.h>


void copy(FILE *tpf,FILE *opf,int j){
	unsigned char s;
	while((ftell(opf)) < j){	
		fread(&s,1,1,tpf);
		fwrite(&s,1,1,opf);
	}
}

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
		int  j = 0;
		fread(&j,4,1,tfp);//read file size
		if(strcmp(vector[2],c) == 0){
			if(s == 'e'){
				FILE *opf = fopen(vector[3],"wb+");
				copy(tfp,opf,j);
				fclose(opf);
				printf("%s file is extracted in %s\n",vector[2],vector[3]);
			}
			else if(s == 'd'){
				printf("file %s doesn't exist\n",vector[2]);
				fseek(tfp,j,SEEK_CUR);//jumped to the end
			
			}
		}
		free(c);
		i = i + 1;
	}
	fclose(tfp);
}
