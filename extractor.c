// used to extract files from the tar 

// for output :
//  ./a.out tar_file_name

#include<stdio.h>
#include<stdlib.h>


void copy1(FILE *tpf,FILE *opf,int j){
	unsigned char s;
	while((ftell(opf)) < j){	
		fread(&s,1,1,tpf);
		fwrite(&s,1,1,opf);
	}
}

void main(int count, char *vector[]){
	FILE *tpf = fopen(vector[1], "rb");//read karo input
	int l=0, n=0;
	fread(&n,4,1,tpf);//number of files
	while(l<n){
		unsigned int k=0, j=0;
		fread(&k,4,1,tpf);//file ke naam ka size
		char *c = (char*)malloc((sizeof(char))*k);
		fread(c,k,1,tpf);//file ka naam
		unsigned char s;
		fread(&s,1,1,tpf);//reading flag
		FILE *opf = fopen(c, "wb");//var c ke naam ka file open hua hai
		fread(&j,4,1,tpf);//file size jitna byte copy karna hai
		if(s == 'e'){
			copy1(tpf,opf,j);
			printf("%s\n",c);
		}
		else if(s == 'd'){
			fseek(tpf,j,SEEK_CUR);//jumped to end
		}
		free(c);
		fclose(opf);
		l++;
	}
	fclose(tpf);

}



