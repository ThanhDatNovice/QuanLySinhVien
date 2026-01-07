#include <stdio.h>
#include<stdlib.h>
#include <string.h>

int current_mssv = 1000;

struct sv{
	int mssv;
	char * ten_sv;
	float dtb;
};

struct list{
	sv * std;
	list * next_std;
};
//--------------------------------------------Funtions enter number data-------------------------------------------------------------


// return data ex: id_student
int enter_integer_number(){
	int a;
	scanf("%d", &a);
	return a;
}

// return data ex: average score
float enter_real_number(){
	float a;
	scanf("%f", &a);
	return a;
}




//--------------------------------------------Funtions string processing-------------------------------------------------------------

//funtion delete \n when enter.
void delete_enter(char text[], int & size_text){
	if(text[size_text -2] == '\n'){
		text[size_text -2] = text[size_text -1];
		size_text --;	
	}

}
//enter string.
char * index_string(){
	char text[200];
//	char * text = (char*)malloc(200 * sizeof(char));
	
	fgets(text, sizeof(text), stdin);

	//bug in proggram.(intput : hello but output: ello
//	puts(text);

	int size_of_text = strlen(text);
	

	char * text_pointer = (char*)malloc((size_of_text-1) * sizeof(char));
	delete_enter(text, size_of_text);

	strcpy(text_pointer, text);
	
	return text_pointer;
}

char * enter_Name(){
	char * name = NULL;
	int checked;
	do{
		checked = 0;
		name = index_string();
		
		int size_name = strlen(name);
		
		
		//check ten xem co so hay ky tu dac biet khong
		for(int i = 0; i< size_name-1; i++){
			if(checked == 1){
				break;
			}
			if(name[i] != 32){
				if((name[i] < 65 || name[i] > 90) && (name[i] < 97 || name[i] > 122)){
					checked = 1;
				}				
			}
		}
		
		//kiem tra index viet hoa viet thuong
		if(checked == 0){
			for(int i = 0; i < size_name-1; i++){
				if(name[i] != 32){
					if((name[0] >= 97) || ((name[i-1] == 32)&& (name[i] >= 97))){
						name[i] -= 32;
					}else if(name[i] <= 90){
						name[i] += 32;
					}
				}
			}
		}
	}while(checked == 1);

	return name;

}

int data_string(char * string){
	int size_string = strlen(string);
	int i;
	for(i = size_string-1; i >= 0; i--){
		if(i -1 >= 0){
			if(string[i-1] == '\n'){
				break;
			}	
		}
		
	}

	return string[i];

}



//--------------------------------------------Funtions information of student-------------------------------------------------------------

//creat one student
sv* creat_sv(){
	sv * student = (sv*)malloc(sizeof(sv));
	student -> mssv = current_mssv;
	printf("\nENTER NAME OF STUDENT: ");
	getchar();
	student -> ten_sv = enter_Name();
	printf("\nENTER AVERAGE SCORE: ");
//	getchar();
	student -> dtb = enter_real_number();
	
	return student;
}

//output one student
void check_student(sv * std){
	printf("Name student: ");
	puts(std -> ten_sv);
	printf("MSSV student: %d", std-> mssv);
	printf("Average score: %.2f", std -> dtb);
}

void check_list_student(sv ** table, int size){
	if(table == NULL){
		printf("\nList student managerment IS EMPTY");
	}else{
		int stt = 1;
		for(int i = 0; i < size; i++){
			if(table[i] != NULL){
				printf("\nSTT: %d", stt);
				check_student(table[i]);
				stt++;
			}
		}
	}
}
//--------------------------------------------Funtions LINK LIST-------------------------------------------------------------

list * creat_node_link_list(sv * student){
	list * nNode = (list*)malloc(sizeof(list));
	nNode ->  std = student;
	nNode -> next_std = NULL;
	return nNode;
}
void add_to_link_list_student(list *& link_list_std, sv * ele){ //ele = element = student
	
	//if head == NULL is allocation
	if(link_list_std == NULL){
		link_list_std = creat_node_link_list(ele);
	}else{
		
		//data of char (vd: hello is key_data = value of data(h)
		int key_data = data_string(ele -> ten_sv);
		list * new_student = creat_node_link_list(ele);
			printf("\t%d - %c", key_data, key_data);

		list * temp = link_list_std;
		int temp_key_data = data_string(temp -> std -> ten_sv);
				printf("\t%d - %c", temp_key_data, temp_key_data);

		if(key_data <= temp_key_data){
			link_list_std = new_student;
			new_student -> next_std = temp;
			
			printf("\n\n\n\n\nCASE 1");
		}else{
			while(temp -> next_std != NULL){
				if((data_string(temp -> std -> ten_sv) <= key_data) &&(data_string(temp -> next_std -> std -> ten_sv) >= key_data)){
					break;
				}
				temp = temp -> next_std;
			}	
			
			if(temp -> next_std == NULL){
		
					printf("\nCASE 3");
				temp -> next_std = new_student;
			}else{
				
					printf("\nCASE 2");
				new_student = temp -> next_std;
				temp -> next_std = new_student;
			}		
		}

		
	}
}


//funtion output lish student case link list


void print_link_list_student(list * head){
	printf("\n\t\t-------------------LIST STUDENT-------------------\n");
	
	list * temp = head;
	int stt = 1;
	while( temp != NULL){
		printf("\n\nSTT: %d\t\tName: %s, ID: %d, AVERAGE SOCRE: %.2f", stt, temp -> std -> ten_sv, temp -> std -> mssv, temp -> std -> dtb);
		stt++;
		temp = temp -> next_std;
	}	
}


//--------------------------------------------Funtions hash table-------------------------------------------------------------

//all pointer point to NULL
void point_to_NULL(sv **& table, int size){
	for(int i = 0; i < size; i++){
		table[i] = NULL;
	}
}

//creat table 
sv ** creat_table_sv(int size){
	sv ** table = (sv**)malloc(size * sizeof(sv*));
	
	//all pointer to null
	point_to_NULL(table, size);
	return table;
}

int hash_data(int mssv, int size){
	int value = mssv % size;
	return value;
}


int collision_index(sv ** table, int size, int index){
	int x = 1;

	while(table[index] != NULL){
		index = x * index % 11;
		x++;
	}
	return index;
	
}

int load_factor(sv ** table, int size){
	int element = 0;
	for(int i = 0; i < size; i++){
		if(table[i] != NULL){
			element ++;
		}
	}
	float result = element / size;
	return(result >=0.5)? 1:0;
}

void rehash(sv ** old_table, int old_size, sv ** new_table, int new_size){
	for(int i = 0; i < old_size; i++){
		if(old_table[i] != NULL){
			int index = hash_data(old_table[i] ->mssv , new_size);
			if(new_table[index] != NULL){
				collision_index(new_table, new_size, index);
			}
			new_table[index] = old_table[i];
		}
	}
}

void insert_table(sv **& table, int &size, list *& link_list){
	if(table == NULL){
		table = creat_table_sv(size);
	}
		sv * std = creat_sv();
		
		printf("\nin4 student: ");
		//---------------------------------------------hash table funtions
		
		//hash find new_index
		int index = hash_data(std -> mssv, size);
		
		//if index != NULL(collision)
		if(table[index] != NULL){
			index = collision_index(table, size, index);
		}
		
		//assgin address
		table[index] = std;
		
		current_mssv++;
		if(load_factor(table, size) == 1){
			int old_size = size;
			size *= 2;
			sv ** new_table = creat_table_sv(size);
			point_to_NULL(new_table, size);
			rehash(table, old_size, new_table, size);
			
			table = new_table;
			
			printf("\n\n\tREHASHING");
		}
		add_to_link_list_student(link_list, std);	
}










int main (){
	sv** list_data_student = NULL;
	list * link_list_student = NULL;
	int size_list_student = 3;
	for(int i = 0; i < 3; i++){
		insert_table(list_data_student, size_list_student, link_list_student);
	}
	check_list_student(list_data_student, size_list_student);


	print_link_list_student(link_list_student);
}
