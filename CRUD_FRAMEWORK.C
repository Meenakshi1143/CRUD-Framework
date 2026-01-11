// CRUD Framework

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FIELD_NAMES_FILE "fieldNames.cfg"
#define MENU_FILE "readMenu.cfg"
#define DATA_FILE "data.txt"

#define SIZE_OF_MENU 100
#define SIZE_OF_FIELDS 50
#define MAX_FIELD_COUNT 3

char fields[MAX_FIELD_COUNT][SIZE_OF_FIELDS];
char record[MAX_FIELD_COUNT][SIZE_OF_FIELDS];

int fieldCount = 0, counter;
FILE *fpFields, *fpMenu, *fpData;

void loadFieldsIntoArray();
void removeNewLine();
void printMenu();

void create_record();
void read_all_records();
void update_record();
void delete_record();

int main()
{
	int choice;

	loadFieldsIntoArray();

	while(1)
	{
		printf("\n--------MENU--------\n");
		printMenu();
		printf("\nEnter your choice: ");
		scanf("%d", &choice);
		getchar();

		switch (choice)
		{
		case 1:
			create_record();
			break;
		case 2:
			read_all_records();
			break;
		case 3:
			update_record();
			break;
		case 4:
			delete_record();
			break;
		case 5:
			exit(0);
		}
	}
}

void loadFieldsIntoArray()
{
	fieldCount = 0;
	fpFields = fopen(FIELD_NAMES_FILE, "r");
	if (fpFields == NULL)
	{
	    printf("Field file not found\n");
	    exit(0);
	}

	while (fgets (fields[fieldCount], SIZE_OF_FIELDS, fpFields))
	{
		removeNewLine(fields[fieldCount]);
		fieldCount ++;
	}
	fclose(fpFields);
}


void removeNewLine(char *text)
{
	char *lastletter = &text[strlen(text) - 1];
	if (*lastletter  == '\n')
	{
		*lastletter = '\0';
	}
}

void printMenu()
{
	char menuList[SIZE_OF_MENU];
	fpMenu = fopen(MENU_FILE, "r");
	if (fpMenu == NULL)
	{
	    printf("Menu file not found\n");
	    return;
	}
	while(fgets(menuList, SIZE_OF_MENU, fpMenu))
	{
		printf("%s", menuList);
	}
	fclose(fpMenu);
}

void create_record()
{
	char fieldValue[SIZE_OF_FIELDS];
	fpData = fopen(DATA_FILE, "ab");
	if (fpData == NULL)
	{
	    printf("Unable to open data file\n");
	    return;
	}
	for (counter = 0; counter < fieldCount; counter++)
	{
		printf("Enter %s: ", fields[counter]);
		fgets (fieldValue, SIZE_OF_FIELDS, stdin);
		removeNewLine(fieldValue);
		fwrite (fieldValue, SIZE_OF_FIELDS, 1, fpData);
	}
	fclose(fpData);
	printf("Record created successfully\n");
}

void read_all_records()
{
	fpData = fopen(DATA_FILE, "rb");
	if (!fpData)
	{
		printf("No records found\n");
		return;
	}
	while (1)
	{
		for (counter = 0; counter < fieldCount; counter ++)
		{
			if (fread(record[counter], SIZE_OF_FIELDS, 1, fpData) != 1)
			{
				fclose(fpData);
				return;
			}

			record[counter][SIZE_OF_FIELDS - 1] = '\0';
		}

		//
		if (record[0][0] == '\0')
            continue;

        for (counter = 0; counter < fieldCount; counter++)
            printf("%s ", record[counter]);

		printf("\n");
	}
}

void update_record()
{
    char searchKey[SIZE_OF_FIELDS];
    char newValue[SIZE_OF_FIELDS];

    fpData = fopen(DATA_FILE, "rb+");

    if (!fpData)
    {
        printf("File not found\n");
        return;
    }

    printf("Enter %s to update: ", fields[0]);
    fgets(searchKey, SIZE_OF_FIELDS, stdin);
    removeNewLine(searchKey);

    while (fread(record[0], SIZE_OF_FIELDS, 1, fpData) == 1)
    {
        for (counter = 1; counter < fieldCount; counter++)
        {
            if (fread(record[counter], SIZE_OF_FIELDS, 1, fpData) != 1)
            {
            	fclose(fpData);
                printf("Record not found\n");
                return;
            }
        }

        if (strcmp(record[0], searchKey) == 0)
        {
            printf("Enter new %s: ", fields[2]);
            fgets(newValue, SIZE_OF_FIELDS, stdin);
            removeNewLine(newValue);

            fseek(fpData, -SIZE_OF_FIELDS, SEEK_CUR);
            fwrite(newValue, SIZE_OF_FIELDS, 1, fpData);

            fclose(fpData);
            printf("Record updated successfully\n");
            return;
        }
    }
}


void delete_record()
{
    char searchKey[SIZE_OF_FIELDS];
    char emptyField[SIZE_OF_FIELDS] = "";

    fpData = fopen(DATA_FILE, "rb+");
    if (!fpData)
    {
        printf("File not found\n");
        return;
    }

    printf("Enter %s to delete: ", fields[0]);
    fgets(searchKey, SIZE_OF_FIELDS, stdin);
    removeNewLine(searchKey);

    while (1)
    {
        for (counter = 0; counter < fieldCount; counter++)
        {
            if (fread(record[counter], SIZE_OF_FIELDS, 1, fpData) != 1)
            {
                fclose(fpData);
                printf("Record not found\n");
                return;
            }
        }

        if (strcmp(record[0], searchKey) == 0)
        {
            fseek(fpData, -(fieldCount * SIZE_OF_FIELDS), SEEK_CUR);
            for (counter = 0; counter < fieldCount; counter++)
            {
                fwrite(emptyField, SIZE_OF_FIELDS, 1, fpData);
            }

            fclose(fpData);
            printf("Record deleted successfully\n");
            return;
        }
    }
}