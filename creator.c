
//creates tar file

// for output :
// ./a.out name_for_tar_file file_1 file_2 ... file_n


//structure followed :
	//count of files
	//size of name
	//name of file
	//status of file
	//size of file
	//actual data

	
#include<stdio.h>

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
return k;
}

void main(int count, char *vector[]){
	int i = 2;
	if(count < 3){
		if(count == 1){
			printf("warning : enter file names\n");
			return;
		}
	}
	else if(count >= 3){
		FILE *opf = fopen(vector[1], "ab");	
		int k = (count - 2);
		fwrite(&k,4,1,opf);//total number of files
		while(i<count){
			FILE *ipf = fopen(vector[i], "rb");
			if(ipf == NULL){
				printf("file does not exist\n");
				return;
			}
			int n = name_size(vector[i]);
			fwrite(&n,4,1,opf);//file ke naam ka size
			fwrite(vector[i],n,1,opf);//file ka naam
			unsigned char s = 'e';
			fwrite(&s,1,1,opf); //flag added for status
			int l =	file_size(ipf);
			fwrite(&l,4,1,opf); //wrote file size
			fseek(ipf,0,SEEK_SET);
			copy(ipf,opf,l);
			printf("%d\t%s\n",i,vector[i]);
			fclose(ipf);
			i++;
		}
	fclose(opf);
	}
}
