#include "invert.h"
void search_database(M_node *HT[]){
	char word[20];
	printf("Enter the word to be searched:");
	scanf("%s",word);
	int index=get_index(word);
	M_node *temp=HT[index];
	if(temp==NULL){
		printf("Word not found!\n");
	}
	while(temp!=NULL){
		if(strcmp(temp->word,word)==0){
			printf("---------------------%s is available in %d files--------------------\n",word,temp->file_count);
			int s_no=1;
			S_node *stmp=temp->sub_link;
			while(stmp!=NULL){
				printf("%d.%s -%d times\n",s_no++,stmp->file_name,stmp->word_count);
				stmp=stmp->sub_link;
			}
			break;
		}
		temp=temp->main_link;
	}
}


	

