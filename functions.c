#include "mp3_header.h"
//Validation for view and edit
int validate_cla(int argc, char *argv[], struct MP3 *mp3)
{
    char *extn;
    if( argc == 1 )
    {
	printf("------------------------------------------------------------------------------\n");
	printf("ERROR: ./a.out : INVALID ARGUMENTS\n");
	printf("USAGE : To view please pass like: ./a.out -v mp3filename\n");
	printf("To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n");
    // if a new name is having space in it use double quotes "" example : ./a.out -e -t "The song" sample.mp3
	printf("To get help pass like : ./a.out --help\n");
	printf("------------------------------------------------------------------------------\n");
	return 0;
    }
    // command line for help
    if( argc ==2 && ((strcmp(argv[1], "--help") == 0) || (strcmp(argv[1], "-h") == 0) ||
                    (strcmp(argv[1], "-help") == 0)))
    {
	printf("------------------------------->HELP<-----------------------------------------\n");
	printf("1. -v -> to view mp3 file contents\n");
	printf("2. -e -> to edit mp3 file contents\n");
	printf("\t\t2.1. -t -> to edit song title\n");
	printf("\t\t2.2. -a -> to edit artist name\n");
	printf("\t\t2.3. -A -> to edit album name\n");
	printf("\t\t2.4. -y -> to edit year\n");
	printf("\t\t2.5. -m -> to edit content\n");
	printf("\t\t2.6. -c -> to edit comment\n");
	printf("------------------------------------------------------------------------------\n");
	return 10; 
    }
    // View
    if(strcmp(argv[1], "-v")==0)
    {
        if(argc != 3)
        {
            printf("Error-> Invalid arguments for viewing\n");
            return 0;
        }
		printf("VALIDATION FOR VIEWING ARGUMENTS STARTED...\n");
		extn = strrchr(argv[2], '.');
		if (extn == NULL || strcmp(extn, ".mp3") != 0)
        {
            printf("Error -> The File must be a .mp3 file\n");
            return 0;
        }
        mp3->mp3_filename = argv[2];
        mp3->org_mp3_fptr = fopen(argv[2],"rb");
        if(mp3->org_mp3_fptr == NULL)
        {
            printf("Error-> Unable to open MP3 file\n");
            return 0;
        }
        printf("VALIDATION COMPLETED SUCCESSFULLY\n");
        return VIEW;
    }
    //edit
    else if(strcmp(argv[1],"-e")==0)
    {
        printf("VALIDATION FOR EDITING ARGUMENTS STARTED...\n");
        if(argc != 5)
        {
            printf("Error -> Invalid arguments for editing\n");
            return 0;
        }

        if(strcmp(argv[2],"-t") != 0 && strcmp(argv[2],"-a") != 0 && strcmp(argv[2],"-A") != 0 &&
           strcmp(argv[2],"-y") != 0 && strcmp(argv[2],"-m") != 0 && strcmp(argv[2],"-c") != 0)
        {
            printf("Error -> Invalid editing option\n");
            return 0;
        }

        if(argv[3][0]=='\0')
        {
            printf("Error -> Editing text cannot be empty\n");
            return 0;
        }
        extn = strrchr(argv[4],'.');
        if(extn == NULL || strcmp(extn,".mp3") != 0)
        {
            printf("Error -> File must have .mp3 extension\n");
            return 0;
        }
        
        mp3->mp3_filename = argv[4];
        mp3->org_mp3_fptr = fopen(mp3->mp3_filename,"rb");
        if(mp3->org_mp3_fptr == NULL)
        {
            printf("Error -> Unable to open MP3 file\n");
            return 0;
        }
        printf("VALIDATION COMPLETED SUCCESSFULLY\n");
        return EDIT;
    }
    else //Invalid
    {
        printf("Error -> Invalid arguments\n");
        return 0;
    }

}

// Conversion of endianess
void toggle_endianess(struct MP3 *mp3, int *size)
{
    unsigned char *ptr=(unsigned char *)size;
    int i;
    unsigned char temp;

    for(i=0;i<sizeof(*size)/2;i++)
    {
        temp=ptr[i];
        ptr[i]=ptr[sizeof(*size)-1-i];
        ptr[sizeof(*size)-1-i]=temp;
    }
}

