//to add file to the existing tar

//for output :
//./a.out tar_file_name file_to_be_added

#include<stdio.h>
#include<stdlib.h>

void copy(FILE *ipf, FILE *opf, int l){
	unsigned char c;

	while(l>0){
		fread(&c,1,1,ipf);
		fwrite(&c,1,1,opf);
		l--;
	}
}

int name_size(char *c){
	int i = 0, count=0;
	while(*(c+i) != '\0'){
		count++;
		i++;
	}
return count;
}

int file_size(FILE *ipf){
	fseek(ipf,0,SEEK_END);
	int k = ftell(ipf);
	fseek(ipf,0,SEEK_SET);
return k;
}

unsigned int readAt(FILE *ipf, int n){
	unsigned char *c = malloc(sizeof(int)*1);
	fseek(ipf,(4*n),SEEK_SET);
	fread(c,4,1,ipf);
	return *((int*)c);
}

void writeAt(FILE *ipf, int n, unsigned int x){
	unsigned char *c = malloc(sizeof(int)*1);
	*((int*)c) = x;
	fseek(ipf,(4*n),SEEK_SET);
	fwrite(c,4,1,ipf);
}

void main(int count, char *vector[]){
	FILE *tpf = fopen(vector[1],"r+"); //open tar file
	fseek(tpf,0,SEEK_END);
	int name_len = 0;		   
	name_len = name_size(vector[2]); //size of name of file to be added
	fwrite(&name_len,4,1,tpf);	 //wrote the size
	fwrite(vector[2],name_len,1,tpf);//wrote the name
	unsigned char s = 'e';
	fwrite(&s,1,1,tpf); //flag added for status
	FILE *ipf = fopen(vector[2],"r");//open file to be added
	int file_len = 0;
	file_len = file_size(ipf);	//check file size
	fwrite(&file_len,4,1,tpf);	//wrote length of file
	copy(ipf,tpf,file_len);		//add new file to tar
	printf("%s file added to tar %s\n",vector[2],vector[1]);
	fclose(ipf);			
	writeAt(tpf,0,(readAt(tpf,0)+1));//increment no. of files
	fclose(tpf);
	
} 
