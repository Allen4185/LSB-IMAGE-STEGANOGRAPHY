/*
NAME:Allen biju
DATE:06-01-24
DESCRIPTION:LSB IMAGE STEGONOGRAPHY
SAMPLE INPUT:
SAMPLE OUTPUT:
*/
#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

int main(int argc,char *argv[])
{
    //defining structure for encoding
	EncodeInfo encInfo;
	//defining structure for decoding
	DecodeInfo decInfo;
	//checking argument count=1
	if(argc==1)
	{
	    //printing message
		printf("Please pass valid arguments.\nINFO : Encoding - minimun 4 arguments.\nINFO : Decoding - minimum 3 arguments\n");
		//returning failure
		return e_failure;
	}
	//calling the check operation type function
	int res = check_operation_type(argv);
	//checking res is equal to zero	
	if(res == 0)
	{
	    //checking argc is wqual to 3 or 2
		if(argc==2 || argc==3)
		{
		    //printing message
			printf("INFO : For encoding please pass minimum 4 arguments like ./a.out -e source_image secret_data_file\n");
			//returning failure
			return e_failure;
		}

		printf("PERFORMING ENCODING\n");
		//calling read and validate function and checking whether it is equal to zero
		if(read_and_validate_encode_args(argv, &encInfo )== 0)
		{
		    //statrting encoding
			do_encoding(&encInfo);
		}
		else
		{
			printf("ENCODING FAILED\n");
			//return e_failure;
		}
	}
	//checking whether res is equal to 1
	else if(res==1)
	{
	    //checking whether argc is equal to 2
		if(argc==2)
		{
			printf("INFO : For decoding please pass minimum 3 arguments like ./a.out -d source_image\n");
			return e_failure;
		}
		printf(" INFO:PERFORMING DECODING\n");
		//checking whether the function called is equal to zero
		if(read_and_validate_decode_args(argv,&decInfo)==0)
		{
		    //starting decoding
			do_decoding(&decInfo);
		}
		else
			printf("DECODING FAILED\n");
	}
	else
		printf("Unsupported\n");

	
}
OperationType check_operation_type(char *argv[])
{
    //checking the argv is -e
	if(!strcmp(argv[1], "-e"))
	{
		return e_encode;
	}
	//checking whether the argv is -d
	else if(!strcmp(argv[1], "-d"))
	{
		return e_decode;
	}
	else
		return e_unsupported;
}

