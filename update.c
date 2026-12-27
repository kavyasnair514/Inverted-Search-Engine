#include "invert.h"
int update_database(M_node *HT[],F_node **head){
	char filename[20];
	char word[20];
	printf("Enter the new file:");
	scanf("%s",filename);
	char *ext=strrchr(filename,'.');
        if(ext==NULL || strcmp(ext,".txt")!=0){
		 printf("Invalid file extension\n");
                 return FAILURE;
        }
        FILE *fp=fopen(filename,"r");
        if(fp==NULL){
		 printf("File does not exist\n");
                 return FAILURE;
        }
        if(fscanf(fp,"%s",word)!=1){
		 printf("File is empty\n");
                 fclose(fp);
                 return FAILURE;
        }
        fclose(fp);
        if(check_duplicates(*head,filename)==FAILURE){
		  printf("File already exists\n");
                  return FAILURE;
        }
        if(insert_last(head,filename)==FAILURE){
		printf("Insertion failed\n");
                return FAILURE;
	}
	S_node *s_temp;
        M_node *m_temp;
        M_node *new_main;
        S_node *new_sub;
	int index;
	fp=fopen(filename,"r");
	while(fscanf(fp,"%s",word)==1){

            index=get_index(word);
            m_temp = HT[index];
            while(m_temp != NULL && strcmp(m_temp->word, word) != 0)
            {
                m_temp = m_temp->main_link;
            }
            if(m_temp == NULL)
            {
                new_main = malloc(sizeof(M_node));
                if(new_main == NULL)
                    return FAILURE;
                new_sub = malloc(sizeof(S_node));
                if(new_sub == NULL)
                {
                    free(new_main);
                    return FAILURE;
                }
                strcpy(new_main->word, word);
                new_main->file_count = 1;
                new_main->sub_link = new_sub;
                new_main->main_link = HT[index];
                HT[index] = new_main;
                strcpy(new_sub->file_name,filename);
                new_sub->word_count = 1;
                new_sub->sub_link = NULL;
            }
            else
            {
                s_temp = m_temp->sub_link;
                while(s_temp != NULL && strcmp(s_temp->file_name,filename) != 0)
                {
                    s_temp = s_temp->sub_link;
                }
                if(s_temp != NULL)
                {
                    s_temp->word_count++;
                }
                else
                {
                    new_sub = malloc(sizeof(S_node));
                    if(new_sub == NULL)
                        return FAILURE;
                    strcpy(new_sub->file_name,filename);
                    new_sub->word_count = 1;
                    new_sub->sub_link = m_temp->sub_link;
                    m_temp->sub_link = new_sub;
                    m_temp->file_count++;
                }
            }
        }

        fclose(fp);
	printf("%s added to the database\n",filename);
	printf("Database updated successfully\n");
	return SUCCESS;
}





