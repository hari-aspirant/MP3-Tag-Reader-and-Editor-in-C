/*
Name of Author : HARI HARA GANESH A
Name of the project: MP3 Tag-Reader
Project number: 3
Date of submission: 5/11/2026
*/
#include "mp3_header.h"
int main(int argc, char *argv[])
{
    /* structure variable declaration */
    struct MP3 mp3;

    //int ret = validate_cla(argc,argv,&mp3);
    int ret = validate_cla(argc, argv,&mp3);
    if(ret == VIEW)
    {
        printf("---------------------------------------------------------------\n");
        printf("             VIEWING THE CONTENT OF MP3  (ID3v2)               \n");
        printf("---------------------------------------------------------------\n");
        view(&mp3);

    }
    else if(ret == EDIT)
    {
        printf("----------------------------------------------------------------\n");
        printf("                  EDITING THE CONTENT OF MP3                    \n");
        printf("----------------------------------------------------------------\n");
        edit(&mp3,argv[3],argv[2]);
    }
    else
    {
        if(ret == 10)
        printf("--->DISPLAYED THE HELP<---\n");
        else
        printf("------Invalid Arguments-------\n");
        return 0;
    }

    return 0;

}
