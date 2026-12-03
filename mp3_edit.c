#include "mp3_header.h"

void edit(struct MP3 *mp3,char *new_text,char *tag)
{
    char selected_tag[5],frame_tag[5],header[10],flags[2],one_byte;
    int frame_size,new_size;
    char *data;
    char buffer[5000];
    int bytes;
    int found=0;

    // copying the tag frame if the edit tag name is found
    if(strcmp(tag,"-t")==0)
        strcpy(selected_tag,"TIT2");
    else if(strcmp(tag,"-a")==0)
        strcpy(selected_tag,"TPE1");
    else if(strcmp(tag,"-A")==0)
        strcpy(selected_tag,"TALB");
    else if(strcmp(tag,"-y")==0)
        strcpy(selected_tag,"TYER");
    else if(strcmp(tag,"-m")==0)
        strcpy(selected_tag,"TCON");
    else if(strcmp(tag,"-c")==0)
        strcpy(selected_tag,"COMM");
    else
    {
        printf("Invalid tag\n");
        return;
    }
    // creating duplicate file
    mp3->dup_mp3_fptr=fopen("temp.mp3","wb");
    if(mp3->dup_mp3_fptr==NULL)
    {
        printf("Error opening temp.mp3\n");
        fclose(mp3->org_mp3_fptr);
        mp3->org_mp3_fptr=NULL;
        return;
    }
    // reading and writing the header bytes to duplicate file
    fread(header,10,1,mp3->org_mp3_fptr);
    fwrite(header,10,1,mp3->dup_mp3_fptr);

    for(int i=0;i<6;i++)
    {
        fread(frame_tag,4,1,mp3->org_mp3_fptr); // reading tag
        frame_tag[4]='\0';
        fread(&frame_size,4,1,mp3->org_mp3_fptr); //reading frame size
        toggle_endianess(mp3,&frame_size); // convertion of endianness
        fread(flags,1,2,mp3->org_mp3_fptr); // reading flags
        fread(&one_byte,1,1,mp3->org_mp3_fptr); // skipping 1 more byte

        if(strcmp(frame_tag,selected_tag)==0) // comparing the tags
        {
            printf("The selected tag %s found and Editing is processing.....\n",selected_tag);
            found=1;
            fseek(mp3->org_mp3_fptr,frame_size-1,SEEK_CUR); // skipping remaining old frame data
            new_size=strlen(new_text)+1; // one more space for NULL char
            fwrite(frame_tag,4,1,mp3->dup_mp3_fptr);
            toggle_endianess(mp3,&new_size); // conversion for writing that in big endian format
            fwrite(&new_size,4,1,mp3->dup_mp3_fptr);
            toggle_endianess(mp3,&new_size);
            fwrite(flags,1,2,mp3->dup_mp3_fptr); //writing flag bytes in duplicate file
            fwrite(&one_byte,1,1,mp3->dup_mp3_fptr); // writing 1 byte
            fwrite(new_text,1,strlen(new_text),mp3->dup_mp3_fptr); // writing the new text file
            printf("The user entered Name is replaced successfully\n");
        }
        else
        {
            // data stores the content of respective tag
            data=malloc(frame_size-1);
            if(data==NULL)
            {
                printf("Memory allocation failed\n");
                break;
            }
            
            fread(data,1,frame_size-1,mp3->org_mp3_fptr);
            // if the tag is not matched it will copy the contents as it is
            fwrite(frame_tag,1,4,mp3->dup_mp3_fptr); // writing the frame tag
            toggle_endianess(mp3,&frame_size);// endianess conversion
            fwrite(&frame_size,1,4,mp3->dup_mp3_fptr);
            toggle_endianess(mp3,&frame_size);
            fwrite(flags,1,2,mp3->dup_mp3_fptr); // writing flag bytes
            fwrite(&one_byte,1,1,mp3->dup_mp3_fptr); // writing encoding byte
            fwrite(data,1,frame_size-1,mp3->dup_mp3_fptr); // writing remaining frame data
            free(data); // free the memory
        }
    }
    // copying the remaining data to duplicate file
    while((bytes=fread(buffer,1,sizeof(buffer),mp3->org_mp3_fptr))>0)
    {
        fwrite(buffer,1,bytes,mp3->dup_mp3_fptr);
    }

    fclose(mp3->org_mp3_fptr);
    fclose(mp3->dup_mp3_fptr);
    mp3->org_mp3_fptr=NULL;
    mp3->dup_mp3_fptr=NULL;

    if(found==0)
    {
        remove("temp.mp3");
        printf("Selected tag not found\n");
        return;
    }
    // Removing the original file and renaming the duplicate file
    if(remove(mp3->mp3_filename)==0)
    {
        if(rename("temp.mp3",mp3->mp3_filename)==0)
            printf("Tag edited successfully\n");
        else
            printf("Error renaming temp.mp3\n");
    }
    else
    {
        printf("Error removing original MP3\n");
    }
}