#include "invert.h"
void save_database(M_node *HT[]){
	FILE *fp=fopen("Backup.txt","w");
	if(fp == NULL){
        printf("Unable to open Backup.txt\n");
        return;
	}
	for(int i=0;i<27;i++){
                if(HT[i]!=NULL){
                        M_node *temp=HT[i];
                        while(temp!=NULL){
                                fprintf(fp,"#%d %s::%d ",i,temp->word,temp->file_count);
                                S_node *stmp=temp->sub_link;
                                while(stmp!=NULL){
                                        fprintf(fp,"#%s:%d ",stmp->file_name,stmp->word_count);
                                        stmp=stmp->sub_link;
                                }
				fprintf(fp,"\n");
                                temp=temp->main_link;
                        }
                }
        }
	fclose(fp);
	printf("Database saved successfully\n");

}
