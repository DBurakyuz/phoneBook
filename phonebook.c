
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STR_SIZE 30

FILE* openFileForUpdate();
FILE* addContact(FILE*,int,char**);
FILE* listContacts(FILE*,int,char**);
FILE* updateContact(FILE*,int,char**);
FILE* exportContacts(FILE*,int,char**);
FILE* deleteContact(FILE*,int,char**);
FILE* searchContacts(FILE*,int,char**);

void displayByIdNumber(FILE*);

typedef struct
{
    int id;
    int inlinePhone;
    char name[STR_SIZE];
    char lName[STR_SIZE];
    char department[STR_SIZE];
}Contact;

int main(int argc,char *argv[])
{
    if(argc == 1)
    {
        printf("this program needs command line arguments..see the homework");
        return 0;
    }
FILE* fPtr = openFileForUpdate();

if(argv[1][0]=='a')
{
    addContact(fPtr,argc,argv);
}
else if(argv[1][0]=='l')
{
    listContacts(fPtr,argc,argv);
}
else if(argv[1][0]=='u')
{
    updateContact(fPtr,argc,argv);
}
else if(argv[1][0]=='e')
{
    exportContacts(fPtr,argc,argv);
}
else if(argv[1][0]=='d')
{
    deleteContact(fPtr,argc,argv);
}
else if(argv[1][0]=='s')
{
    searchContacts(fPtr,argc,argv);
}
else
{
    printf("incorrect arguments..see the homework");
}
fclose(fPtr);
return 0;
}

FILE* openFileForUpdate()
{
    FILE* fPtr=fopen("phoneBook.dat","rb+");
    if(fPtr==NULL)
    {
        printf("cannot open the file..trying to create it now..");
    fPtr=fopen("phoneBook.dat","wb+");
    if(fPtr=NULL)
    {
        printf("cannot crate the file...\n");
        exit(1);
    }
    }
    return fPtr;
}

FILE* addContact(FILE* fPtr,int argc,char **argv)
{
    Contact contact;

    if(argc!=7)
    {
        printf("incorrect arguments: adding a contact to our file requires 7 arguments ,see the homework");
        exit(EXIT_FAILURE);
    }

    contact.id=atoi(argv[2]);
    contact.inlinePhone=atoi(argv[3]);
    strcpy(contact.name,argv[4]);
    strcpy(contact.lName,argv[5]);
    strcpy(contact.department,argv[6]);

    if(contact.id>0)
    {
        fseek(fPtr,sizeof(Contact)*(contact.inlinePhone-1),SEEK_SET);
        fwrite(&contact,sizeof(Contact),1,fPtr);
    }
    else
    {
        printf("contact ids should be greater than 0..exiting");
        exit(EXIT_FAILURE);
    }
    return fPtr;
}
FILE* listContacts(FILE* fPtr,int argc,char **argv)
{
    Contact contact;

    if(argc!=2)
    {
        printf("incorrect arguments:listing needs 2 arguments,see the homework");
        exit(EXIT_FAILURE);
    }
    rewind(fPtr);
    printf("your phone book\n");
    printf("...........\n");
    fread(&contact,sizeof(Contact),1,fPtr);

    while(!feof(fPtr))
    {
        if(contact.inlinePhone>0)
        {
            printf("\n id: %d\n inlinePhone: %d\n name: %s\n lastname: %s\n department: %s\n",
                   contact.id,
                   contact.inlinePhone,
                   contact.name,
                   contact.lName,       
                   contact.department);

                   printf("................\n");
        }
        fread(&contact,sizeof(Contact),1,fPtr);
    }
    return fPtr;
}
FILE* updateContact(FILE *fPtr,int argc,char **argv)
{
   Contact contact;
   int contactP=atoi(argv[2]);// u dan sonra yazdığımız değere eşitlendi.
	

    fseek(fPtr, sizeof(Contact) * (contactP-1), SEEK_SET);
	fread(&contact, sizeof(Contact), 1, fPtr);
	if( contact.inlinePhone != 0 && contactP == contact.inlinePhone){// yeni değerler girilir.
        printf("old id is %d what is the new id: ", contact.id);
        scanf("%d", &contact.id);
        printf("old inline phone is %d what is the new inline phone: ", contact.inlinePhone);
        scanf("%d", &contact.inlinePhone);
        printf("old name is %s what is the new name: ", contact.name);
        scanf("%s", contact.name);
        printf("old last name is %s what is the new lastname: ", contact.lName);
        scanf("%s", contact.lName);
        printf("old department is %s what is the new department: ", contact.department);
        scanf("%s", contact.department);

        fseek(fPtr, (contactP-1)*sizeof(Contact) , SEEK_SET);
        fwrite(&contact, sizeof(Contact), 1, fPtr);
    }
    else{
        fprintf(stdout, "No such a customer\n ");
    }
    return fPtr;
    
}
FILE* exportContacts(FILE *fPtr,int argc,char **argv)
{
   FILE *exportFile = fopen("phoneBook.txt", "w");// yeni dosya açar.
    if (exportFile == NULL) {
        printf("Cannot create the export file..\n");
        exit(1);
    }

    Contact contact;
    rewind(fPtr);// dosyanın başına döner
    while (fread(&contact, sizeof(Contact), 1, fPtr)) {// bütün dosyayı okuyana kadar devam eder.
        if (contact.inlinePhone > 0) {
            fprintf(exportFile, "id: %d\ninline: %d\nname: %s\nlastname: %s\ndepartment: %s\n",
                   contact.id,
                   contact.inlinePhone,
                   contact.name,
                   contact.lName,
                   contact.department);
            fprintf(exportFile, "..........................\n");
        }
    }

    fclose(exportFile);
    printf("Contacts exported successfully to phoneBook.txt\n");

}
FILE* deleteContact(FILE *fPtr,int argc,char **argv)
{

   Contact contact;
   int contactP;
    contactP=atoi(argv[2]);// d den sonra yazdığımız değere eşitlendi.
    

    fseek(fPtr, sizeof(Contact) * (contactP - 1), SEEK_SET);//girilen değerin konumuna gider.
    fread(&contact, sizeof(Contact), 1, fPtr);//okumaya başlar.

    if (contactP != 0) {
        contact.id = 0; // her şeyi siler.
        contact.inlinePhone = 0;
        contact.name[0] = '\0';
        contact.lName[0] = '\0';
        contact.department[0] = '\0';

        fseek(fPtr, sizeof(Contact) * (contactP-1), SEEK_SET);// tekrardan başa gelir ve yazar.
        fwrite(&contact, sizeof(Contact), 1, fPtr);
        printf("Contact deleted successfully.\n");
    } else {
        printf("No such a customer.\n");
    }

    return fPtr;

}
FILE* searchContacts(FILE *fPtr,int argc,char **argv)
{
   Contact contact ;
    rewind(fPtr);
    int num;
    if (*argv[2]=='n')
    {
        rewind(fPtr);
        fread(&contact, sizeof(Contact), 1, fPtr);
        while (!feof(fPtr))
        {
            if (strcmp(argv[3],contact.name)==0)//str leri karşılaştırır eğer birbirine eşitse yazdırır.
                {
                 printf("\n id: %d\n inlinePhone:%d\n name: %s\n lastname: %s\n department: %s\n",contact.id,contact.inlinePhone,contact.name,contact.lName,contact.department);
                }
            fread(&contact, sizeof(Contact), 1, fPtr);
        }
    }

    else if (*argv[2]=='l')
    {
        rewind(fPtr);
        fread(&contact, sizeof(Contact), 1, fPtr);
        while (!feof(fPtr))
        {
            if (strcmp(argv[3],contact.lName)==0)
                {
                 printf("\n id: %d\n inlinePhone:%d\n name: %s\n lastname: %s\n department: %s\n",contact.id,contact.inlinePhone,contact.name,contact.lName,contact.department);
                }
            fread(&contact, sizeof(Contact), 1, fPtr);
        }
    }
    
    else if (*argv[2]=='p')
    {
        num=atoi(argv[3]);
        fseek(fPtr, sizeof(Contact) * (num-1), SEEK_SET);
	    fread(&contact, sizeof(Contact), 1, fPtr);
        while (!feof(fPtr))
        {
            if (num !=0 && num == contact.inlinePhone)
                {
                 printf("\n id: %d\n inlinePhone:%d\n name: %s\n lastname: %s\n department: %s\n",contact.id,contact.inlinePhone,contact.name,contact.lName,contact.department);
                }
            fread(&contact, sizeof(Contact), 1, fPtr);
            
        }
    }
    
    else if (*argv[2]=='d')
    {
        rewind(fPtr);
        fread(&contact, sizeof(Contact), 1, fPtr);
        while (!feof(fPtr))
        {
            if (strcmp(argv[3],contact.department)==0)
                {
                 printf("\n id: %d\n inlinePhone:%d\n name: %s\n lastname: %s\n department: %s\n",contact.id,contact.inlinePhone,contact.name,contact.lName,contact.department);
                }
            fread(&contact, sizeof(Contact), 1, fPtr);
        }
    }
    
    return fPtr;
    
}