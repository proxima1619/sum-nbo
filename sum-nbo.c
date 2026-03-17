#include <stdio.h>
#include <stdint.h>
#include <netinet/in.h>

int main (int argc, char *argv[]){
	
	if (argc < 2){
		printf("No input file\n");
		return 1;
	}

	uint32_t sum = 0;

	for (int i = 1 ; i < argc ; i++){
		
		FILE *fp = fopen(argv[i], "rb");
		if (fp == NULL){
			printf("file open error");
			return 1;
		}
		
		uint32_t nvalue;
		size_t n = fread(&nvalue, 4, 1, fp);

		if (n != 1) {
    			printf("file read error\n");
    			fclose(fp);
    			return 1;
		}
		
		uint32_t value = ntohl(nvalue);
		
		if (i > 1) {
            		printf(" + ");
        	}	

        	printf("%d(0x%08x)", value, value);

		sum += value;

        	fclose(fp);
		
	}
	
	printf(" = %u(0x%08x)\n", sum, sum);

	return 0;

} 
