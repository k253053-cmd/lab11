#include<stdio.h>
#include<string.h>

struct student{
char name[50];
int rollno;
float marks[3];
float percentage;
char grade[3];
};

struct student students[100];
int count=0;

void calculatepercentage(int index){
float total=students[index].marks[0]+students[index].marks[1]+students[index].marks[2];
students[index].percentage=total/3.0;
}

void calculategrade(int index){
float p=students[index].percentage;
if(p>=90){
strcpy(students[index].grade,"a+");
}
else if(p>=80){
strcpy(students[index].grade,"a");
}
else if(p>=70){
strcpy(students[index].grade,"b+");
}
else if(p>=60){
strcpy(students[index].grade,"b");
}
else if(p>=50){
strcpy(students[index].grade,"c");
}
else{
strcpy(students[index].grade,"f");
}
}

int validatemarks(float m){
if(m>=0 && m<=100){
return 1;
}
return 0;
}

void addstudent(){
printf("enter student name: ");
scanf("%s",students[count].name);
printf("enter roll number: ");
scanf("%d",&students[count].rollno);
printf("enter marks in subject 1 (0-100): ");
scanf("%f",&students[count].marks[0]);
if(!validatemarks(students[count].marks[0])){
printf("invalid marks! must be 0-100\n");
return;
}
printf("enter marks in subject 2 (0-100): ");
scanf("%f",&students[count].marks[1]);
if(!validatemarks(students[count].marks[1])){
printf("invalid marks! must be 0-100\n");
return;
}
printf("enter marks in subject 3 (0-100): ");
scanf("%f",&students[count].marks[2]);
if(!validatemarks(students[count].marks[2])){
printf("invalid marks! must be 0-100\n");
return;
}
calculatepercentage(count);
calculategrade(count);
count++;
printf("student added successfully!\n");
}

void displaystudent(int index){
printf("name: %s\n",students[index].name);
printf("roll number: %d\n",students[index].rollno);
printf("marks: %.2f, %.2f, %.2f\n",students[index].marks[0],students[index].marks[1],students[index].marks[2]);
printf("percentage: %.2f%%\n",students[index].percentage);
printf("grade: %s\n",students[index].grade);
}

void displayall(){
if(count==0){
printf("no students found!\n");
return;
}
for(int i=0;i<count;i++){
printf("\n--- student %d ---\n",i+1);
displaystudent(i);
}
}

void searchbyrollno(){
int roll;
printf("enter roll number to search: ");
scanf("%d",&roll);
for(int i=0;i<count;i++){
if(students[i].rollno==roll){
printf("\nstudent found!\n");
displaystudent(i);
return;
}
}
printf("student not found!\n");
}

void searchbyname(){
char name[50];
printf("enter name to search: ");
scanf("%s",name);
for(int i=0;i<count;i++){
if(strcmp(students[i].name,name)==0){
printf("\nstudent found!\n");
displaystudent(i);
return;
}
}
printf("student not found!\n");
}

void findbygrade(){
char grade[3];
printf("enter grade to search (a+/a/b+/b/c/f): ");
scanf("%s",grade);
int found=0;
printf("\nstudents with grade %s:\n",grade);
for(int i=0;i<count;i++){
if(strcmp(students[i].grade,grade)==0){
displaystudent(i);
printf("\n");
found=1;
}
}
if(!found){
printf("no students found with grade %s\n",grade);
}
}

float calculateclassaverage(){
if(count==0) return 0;
float total=0;
for(int i=0;i<count;i++){
total+=students[i].percentage;
}
return total/count;
}

void displayabovebelowaverage(){
float avg=calculateclassaverage();
printf("\nclass average: %.2f%%\n",avg);
printf("\n--- students above average ---\n");
for(int i=0;i<count;i++){
if(students[i].percentage>avg){
displaystudent(i);
printf("\n");
}
}
printf("\n--- students below average ---\n");
for(int i=0;i<count;i++){
if(students[i].percentage<avg){
displaystudent(i);
printf("\n");
}
}
}

void displayranks(){
if(count==0){
printf("no students found!\n");
return;
}
int ranks[100];
for(int i=0;i<count;i++){
ranks[i]=1;
for(int j=0;j<count;j++){
if(students[j].percentage>students[i].percentage){
ranks[i]++;
}
}
}
printf("\n--- student ranks ---\n");
for(int i=0;i<count;i++){
printf("rank %d: %s (%.2f%%)\n",ranks[i],students[i].name,students[i].percentage);
}
}

int main(){
int choice;
while(1){
printf("\n=== student record system ===\n");
printf("1. add student\n");
printf("2. display all students\n");
printf("3. search by roll number\n");
printf("4. search by name\n");
printf("5. find students by grade\n");
printf("6. display class average and above/below\n");
printf("7. display student ranks\n");
printf("8. exit\n");
printf("enter choice: ");
scanf("%d",&choice);
switch(choice){
case 1: addstudent(); break;
case 2: displayall(); break;
case 3: searchbyrollno(); break;
case 4: searchbyname(); break;
case 5: findbygrade(); break;
case 6: displayabovebelowaverage(); break;
case 7: displayranks(); break;
case 8: return 0;
default: printf("invalid choice!\n");
}
}
return 0;
}
