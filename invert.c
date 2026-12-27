#include "invert.h"
int insert_last(F_node **head, char *f_name){
	F_node *new=malloc(sizeof(F_node));
	if(new==NULL){
		return FAILURE;
	}
	strcpy(new->f_name,f_name);
	new->link=NULL;
	if(*head==NULL){
		*head=new;
		return SUCCESS;
	}
	F_node *temp=*head;
	while(temp->link!=NULL){
		temp=temp->link;
	}
	temp->link=new;
	return SUCCESS;
}



void validate_files(char *argv[],int argc, F_node **head){
	FILE *fp;
	char word[20];
	for(int i=1;i<argc;i++){
		char *ext=strrchr(argv[i],'.');
		if(ext==NULL || strcmp(ext,".txt")!=0){
			continue;
		}
		fp=fopen(argv[i],"r");
		if(fp==NULL){
			continue;
		}
		if(fscanf(fp,"%s",word)!=1){
			fclose(fp);
			continue;
		}
		fclose(fp);
		if(check_duplicates(*head,argv[i])==FAILURE){
					continue;
		}
		insert_last(head,argv[i]);
	}
}
int check_duplicates(F_node *head, char *f_name){
         F_node *temp=head;
         while(temp!=NULL){
		 if(strcmp(temp->f_name,f_name)==0){
			 return FAILURE;
                  }
                  temp=temp->link;
         }
	 return SUCCESS;
}
int get_index(char word[]){

           if(word[0]>='A' && word[0]<='Z'){
                   return (word[0]-'A');
           }
           else if(word[0]>='a' && word[0]<='z'){
                    return (word[0]-'a');
           }
           else{
                   return 26;
           }
}


	


		

