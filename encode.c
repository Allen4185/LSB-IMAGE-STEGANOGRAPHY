#include<stdio.h>
#include "encode.h"
#include "types.h"
#include "common.h"
#include <string.h>
int secret_file_size;

/* Function Definitions */
Status read_and_validate_encode_args(char *argv[],EncodeInfo *encInfo)
{
//checking whether the extension is bmp or not
	if(!strcmp(strstr(argv[2],"."),".bmp"))
	{
		encInfo->src_image_fname=argv[2];
	}
	else
	{
		printf("INFO:Read and validation failed\n\n");
		return e_failure;
	}
	//checking whether the extension is txt or not
	if(!strcmp(strstr(argv[3],"."),".txt"))
	{
		encInfo->secret_fname= argv[3];
		strcpy(encInfo->extn_secret_file, ".txt");
	}
	else
	{
		printf("INFO:Read and validation failed\n\n");
		return e_failure;
	}
	//checking whether the argv[4] is equal to null or not
	if(argv[4]!=NULL)
	{
       
		if(!strcmp(strstr(argv[4],"."),".bmp"))
		{
			encInfo->stego_image_fname=argv[4];
			printf("INFO:Read and validation is Successfully executed");
			return e_success;
		}

	}
	else
	{
	    //if it is null adding the filename
		char *newfilename="Output.bmp";
		encInfo->stego_image_fname=newfilename;
		printf("\nINFO:Output file not mentioned.Default file added\n\n");
		printf("INFO:Read and validation executed successfully\n\n");
	}

	//step 1:collect argv[2] and check the extension is ".bmp" or not
	//      :if yes  store argv[2] into src_image_fname and goto step 2
	//      :else return e_failure

	//step 2: Collect argv[3] and check if .txt or not 
	//      :if yes store argv[3] into secret_fnames and store .txt in extension secret file string array(secret_data[Max]) and got to step3
	//      :else return failure

	//step 3:check argv[4] passed or not
	//      :if yes check extension of output file is .bmp or not
	//                   :if yes stor it in stego_image_fname and return e_sucess
	//                   :if no return e_failure
	//      :else Create default file name output.bmp and store it in stego_image_fname and return e_sucess
	//
	return e_success;
}
Status do_encoding(EncodeInfo *encInfo)//we are calling structure so that we can access the values stored
{
	//All the function calls
	//we can take names of argc by storing in structure
	if(open_files(encInfo)==e_success)//below
	{
		printf("\nInfo:Files opened successfully\n\n");
	}
	else
	{
		printf("Info:files opening failed\n\n");
		return e_failure;
	}

	//Step 1: Call the check_capacity function
	//      :check returining sucess or npt e_succes
	//      :sucesss go to step 2
	//      :failure retutn e_failure
	if(check_capacity(encInfo)==e_success)
	{
		printf("INFO:Space available\n\n");
	}
	else
	{
		printf("INFO:Space not available\n\n");
		return e_failure;;
	}

	//step 2:copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image) fread get 54 byte and fwrite to output.bmp
	//check copy bmp header is esucess or noy like openfiles above
	//      :check returning success or failure
	//      :
	//      sucess ->goto step 3 failure retun e failure
	if(copy_bmp_header(encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_success)
	{
		printf("INFO: Bmp header copied successfully\n\n");
	}
	else
	{
		printf("INFO: Bmp header not copied\n\n");
		return e_failure;
	}

	//Step 3:call encode_magic_string(MAGIC_STRING,encInfo->fptr_src_image,encInfo->fptr_stego_image)
	//      :Check returning e failure or e sucess
	//      :e sucess goto to step 4
	if(encode_magic_string(MAGIC_STRING,encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_success)
	{
		printf("INFO:Magic string encoded successfully\n\n");
	}
	else
	{
		printf("INFO:Magic string not encoded\n\n");
		return e_failure;
	}

	//Step 5:Encode_secrect_file_extn_size(strlen of array with .txt,encInfo->fptr_src_image,encInfo->fptr_stego_image)
	//      : check e success or failure
	//      :if sucesss go to step 5
	if(encode_secret_file_extn_size(strlen(encInfo -> extn_secret_file),encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_success)
	{
		printf("INFO:Secret file extn size is Encoded successfully\n\n");
	}
	else
	{
		printf("INFO:Secret file not encoded\n\n");
		return e_failure;
	}
	if(encode_secret_file_extn(encInfo -> extn_secret_file,encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_success)
	{
		printf("INFO:Secret file extension encoded successfully\n\n");
	}
	else
	{
		printf("INFO:Secret file extension not encoded\n\n");
		return e_failure;
	}

	if(encode_secret_file_size(secret_file_size,encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_success)
	{
		printf("INFO:Secret file size encoded successfully\n\n");
	}
	else
	{
		printf("INFO:Secret file size not encoded\n\n");
		return e_failure;
	}
	if(encode_secret_file_data(encInfo->fptr_secret,encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_success)
	{
		printf("INFO:Secret file data encoded successfully\n\n");
	}
	else
	{
		printf("INFO:Secret file data not encoded\n\n");
		return e_failure;
	}
	if(copy_remaining_img_data(encInfo->fptr_src_image,encInfo->fptr_stego_image)==e_success)
	{
		printf("INFO:Remaining data is copied successfully\n\n");
		return e_success;
	}
	else
	{
		printf("INFO:Remaining data copying failed\n\n");
		return e_failure;
	}
}
Status check_capacity(EncodeInfo *encInfo)
{
	//find size od source image anbd store it into image capacity
	encInfo->image_capacity= get_image_size_for_bmp(encInfo->fptr_src_image);

	//Step 1:Find size of beautiful.bmp and store into uint image_capacity(Structure member)
	//Ster 2: Find the size of secret file
	//Step 3: Compare image capacity (size of magic string(16)+size of extension(32) + Extension (32) +File_size(32) + File_data(file_size*8) +header(54)

	//step 2
	secret_file_size=get_file_size(encInfo->fptr_secret) -1;
	int size=(strlen(MAGIC_STRING)*8)+32+(strlen(encInfo->extn_secret_file))*8+secret_file_size+(secret_file_size*8); //32 is extn size
	if(encInfo->image_capacity > size)
	{
		return e_success;;
	}
	else
	{
		return e_failure;
	}
}

Status copy_bmp_header(FILE *fptr_src_image,FILE *fptr_stego_image)
{
	char buffer[54];
	rewind(fptr_src_image);
	fread(buffer,54 ,1, fptr_src_image);
	if(fwrite(buffer,1, 54, fptr_stego_image)==54)
	{
		return e_success;
	}

	
	//rewind source image file pointer 
	//read 54 byte of data from src image
	//write 54 byte of data into stego image
	//return e_sucess
}
Status encode_magic_string(char *magic_string,FILE *fptr_src_image,FILE *fptr_stego_image)
{
	//first data to image then we have to encode .txt
	int res=encode_data_to_image(magic_string,fptr_src_image,fptr_stego_image);
	if(res==e_success)
	{
		return e_success;
	}


}
Status encode_data_to_image(char *data,FILE *fptr_src_image,FILE *fptr_stego_image)
{
	char image_buffer[8];
	int i=0,flag=0;

	//step 1:read 8 byte of data from src_image
	//Step 2:calling the function encode_byte_to_lsb
	while(data[i]!='\0')
	{
		fread(image_buffer,8,1,fptr_src_image);
		encode_byte_to_lsb(data[i],image_buffer);
		//data of 0 is # and its storing in image_bufer
		//Step 3:Writing the encoded data into stego_image_fname
		if(fwrite(image_buffer, 1,8,fptr_stego_image)==8)
		{

		}
		i++;
	}
	return e_success;

}
Status encode_byte_to_lsb(unsigned char ch,char *buffer)
{
	//Encode Process
	unsigned char bit,clear;
	int i;
	for(i=0;i<=7;i++)
	{
		bit=(ch&(1<<i))>>i;
		clear=buffer[i]&(~(1));
		buffer[i]=clear|bit;
	}
        //return e_success;
	//step 1:get a bit from ch 
	//step 2: clear LSB of buffer[0]
	//step 3:replace LSB buffer[0] with ch
	//step 4:repeat till 8 times
}
Status encode_secret_file_extn_size(int extn_size,FILE *fptr_src_image,FILE *fptr_stego_image)
{
	char image_buffer[32];
	fread(image_buffer,1,32,fptr_src_image);

	//Step 1: Read 32 byte of data from source image
	//Step 2:Call the encode_size_to_lsb
	encode_size_to_lsb(extn_size,image_buffer);
	if(fwrite(image_buffer,1,32,fptr_stego_image)==32)
	{
		return e_success;
	}
	//step 4:Write 32byte to stego_image_fname
}
Status encode_secret_file_extn(char *extn,FILE *fptr_src_image,FILE *fptr_stego_image)
{
    //calling  the function encode_data_to_image
	encode_data_to_image(extn, fptr_src_image,fptr_stego_image);
	return e_success;
}
Status encode_secret_file_size(int file_size,FILE *fptr_src_image,FILE *fptr_stego_image)
{
	char buffer[32];
	//reading the 32 bytes
	fread(buffer,1,32,fptr_src_image);
	//calling function encode_size_to_lsb
	encode_size_to_lsb(file_size,buffer);
	//writing the 32 bytes to fpte stego image
	if(fwrite(buffer,1,32,fptr_stego_image)==32)
	{
		return e_success;
	}
}
Status encode_size_to_lsb(unsigned int size,char *buffer)
{
	unsigned char bit,clear;
	int i;
	//running loop
	for(i=0;i<32;i++)
	{
	    //fetching and replacing the lsb
		bit=(size&(1<<i))>>i;
		clear=buffer[i]&~(1);
		buffer[i]=clear|bit;
	}
}
Status encode_secret_file_data(FILE *fptr_secret,FILE *fptr_src_image,FILE *fptr_stego_image)
{
	char buffer[secret_file_size];
	//to move to the initial position
	rewind(fptr_secret);
	int i;
	for( i=0;i < secret_file_size; i++)
	{
	    //reading the bytes
		fread(&buffer[i],1,1,fptr_secret);
	}	buffer[i] = '\0';
	if(encode_data_to_image(buffer,fptr_src_image,fptr_stego_image)==e_success)
	{
		return e_success;
	}
}
Status copy_remaining_img_data(FILE *fptr_src_image,FILE *fptr_stego_image)
{
	char ch;
	//remaing data is read
	while(fread(&ch,1,1,fptr_src_image)!=0)
	{
	    //remaining data is written to stego image
		fwrite(&ch,1,1,fptr_stego_image);
	}
	return e_success;
}



//Step 1: Get a bit from size
//Step 2: Clear LSB of buffer
//Step 3: Replace the got bit into buffer of 0
//Step 4:repeat 32 times





/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
	uint width, height;
	// Seek to 18th byte
	fseek(fptr_image, 18, SEEK_SET);

	// Read the width (an int)
	fread(&width, sizeof(int), 1, fptr_image);
	printf("width = %u\n\n", width);

	// Read the height (an int)
	fread(&height, sizeof(int), 1, fptr_image);
	printf("height = %u\n\n", height);

	// Return image capacity
	return width * height * 3;
}

int get_file_size(FILE *fptr_secret)
{
	fseek(fptr_secret,0,SEEK_END);
	return ftell(fptr_secret);
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
	// Src Image file
	encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
	// Do Error handling
	if (encInfo->fptr_src_image == NULL)
	{
		perror("fopen");
		fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

		return e_failure;
	}

	// Secret file
	encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
	// Do Error handling
	if (encInfo->fptr_secret == NULL)
	{
		perror("fopen");
		fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

		return e_failure;
	}

	// Stego Image file
	encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
	// Do Error handling
	if (encInfo->fptr_stego_image == NULL)
	{
		perror("fopen");
		fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

		return e_failure;
	}

	// No failure return e_success
	return e_success;
}
