#include "mp3_header.h"

void view(struct MP3 *mp3)
{
    // tag array to store the tag name
    char tag[5];
    int frame_size;
    mp3->org_mp3_fptr=fopen(mp3->mp3_filename,"rb");
    if(mp3->org_mp3_fptr==NULL)
    {
        printf("Error opening MP3 file\n");
        return;
    }
    fseek(mp3->org_mp3_fptr,10,SEEK_SET);
    for(int i=0;i<6;i++)
    {
        fread(tag,1,4,mp3->org_mp3_fptr);
        tag[4]='\0'; // last byte ass NULL to make it as string
        fread(&frame_size,1,4,mp3->org_mp3_fptr); // copy 4 bytes of frame size
        toggle_endianess(mp3,&frame_size); // endianess
        // Skip 2 bytes of flags
        fseek(mp3->org_mp3_fptr,2,SEEK_CUR);
        // Skip 1 byte of encoding '\0'
        fseek(mp3->org_mp3_fptr,1,SEEK_CUR);
        tag_to_name(tag);
        print_tag_data(mp3->org_mp3_fptr,frame_size-1); // removing 1 byte to neglect the size of \0
    }
    printf("----------------------------------------------------------------\n");
    fclose(mp3->org_mp3_fptr);
}

void print_tag_data(FILE *org_mp3_fptr,int frame_size)
{
    char buffer[100];
    int read_size;
    read_size=frame_size;
    fread(buffer,1,read_size,org_mp3_fptr);
    buffer[read_size]='\0';
    printf("%s\n",buffer);
}
void tag_to_name(char *tag)
{
    if(strcmp(tag,"TIT2")==0)
        printf("Title    : ");

    else if(strcmp(tag,"TPE1")==0)
        printf("Artist   : ");

    else if(strcmp(tag,"TALB")==0)
        printf("Album    : ");

    else if(strcmp(tag,"TYER")==0)
        printf("Year     : ");

    else if(strcmp(tag,"TCON")==0)
        printf("Music    : ");

    else if(strcmp(tag,"COMM")==0)
        printf("Comment  : ");
}
