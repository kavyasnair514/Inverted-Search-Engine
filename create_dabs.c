#include "invert.h"

void create_database(M_node *HT[], F_node *head)
{
    F_node *f_temp = head;
    S_node *s_temp;
    M_node *m_temp;
    M_node *new_main;
    S_node *new_sub;

    FILE *fp;
    char word[20];
    int index;
    while(f_temp != NULL)
    {
	fp = fopen(f_temp->f_name, "r");
	if(fp==NULL){
		f_temp = f_temp->link;
		continue;
	}
        while(fscanf(fp, "%19s", word) == 1)
        {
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
                    continue;
                new_sub = malloc(sizeof(S_node));
                if(new_sub == NULL)
                {
                    free(new_main);
                    continue;
                }
                strcpy(new_main->word, word);
                new_main->file_count = 1;
                new_main->sub_link = new_sub;
                new_main->main_link = HT[index];
                HT[index] = new_main;
                strcpy(new_sub->file_name,f_temp->f_name);
                new_sub->word_count = 1;
                new_sub->sub_link = NULL;
            }
            else
            {
                s_temp = m_temp->sub_link;
                while(s_temp != NULL && strcmp(s_temp->file_name,f_temp->f_name) != 0)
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
                        continue;
                    strcpy(new_sub->file_name,f_temp->f_name);
                    new_sub->word_count = 1;
                    new_sub->sub_link = m_temp->sub_link;
                    m_temp->sub_link = new_sub;
                    m_temp->file_count++;
                }
            }
        }

        fclose(fp);
        f_temp = f_temp->link;
    }
}
