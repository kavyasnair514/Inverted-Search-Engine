#include "invert.h"
int update_flag;
int first_create;
int main(int argc,char *argv[]){
	F_node *head=NULL;
	M_node *HT[27];
	int i;
	int option;
	for(int i=0;i<27;i++){
		HT[i]=NULL;
	}
	if(argc==1){
		printf("---------------------------------------------------\n");
		printf("INFO : Insuffecient argument\n");
		printf("please pass the arguments like ./a.out <txt file/files>\n");
		printf("---------------------------------------------------\n");
		return 0;
	}
	validate_files(argv,argc,&head);
	do{
		printf("----------------------------------------------------\n");
		printf("Select your choice among following operations :\n1.Create Database\n2.Display Database\n3.Save Database\n4.search\n5.Update Database\n6.Exit\n");
		printf("-------------------------------------------------\n");
		printf("Enter your choice : ");
		scanf("%d",&option);
		switch(option){
			case 1:
				if(first_create==0){
					create_database(HT,head);
					printf("Database created successfully!\n");
					first_create=1;
				}
				else{
					printf("Cannot create database multiple times\n");
				}
				break;
			case 2:
				if(first_create ==0){
					printf("Database not created yet\nNo data to display\n");
					break;
				}
				display_database(HT);
                                break;
			case 3:
				if(first_create ==0){
					printf("Cannot save Database before Creation\n");
					break;
				}
				save_database(HT);
				break;
			case 4:
				if(first_create ==0){
					printf("Database not created yet\nNo data to search\n");
                                        break;
                                }
                                search_database(HT);
                                break;


			case 5:
                                update_flag = 1;
				if(first_create ==0){
					printf("Cannot update database before creating\n");
                                        break;
                                }
                                update_database(HT,&head);
				break;
			case 6:
				printf("Exiting.............\n");
                                break;

			default:
				 printf("INFO : Please enter the valid option\n");
		}
	}while(option!=6);
        return 0;
}


