#include "invert.h"
void display_database(M_node *HT[]){
	printf("--------------------DATABASE-------------------------");
	for(int i=0;i<27;i++){
		if(HT[i]!=NULL){
			M_node *temp=HT[i];
			while(temp!=NULL){
				printf("#%d %s::%d ",i,temp->word,temp->file_count);
				S_node *stmp=temp->sub_link;
				while(stmp!=NULL){
					printf("#%s:%d ",stmp->file_name,stmp->word_count);
					stmp=stmp->sub_link;
				}
				printf("\n");
				temp=temp->main_link;
			}
		}
	}
}


