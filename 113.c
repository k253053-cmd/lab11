#include<stdio.h>
#include<string.h>
#include<time.h>

struct employee{
int empid;
char name[50];
char department[20];
char designation[20];
float salary;
int joinyear;
int joinmonth;
int joinday;
char phone[15];
char email[50];
int yearsinrole;
};

struct employee employees[100];
int count=0;

void getcurrentyear(int *year,int *month,int *day){
time_t t=time(NULL);
struct tm tm=*localtime(&t);
*year=tm.tm_year+1900;
*month=tm.tm_mon+1;
*day=tm.tm_mday;
}

int calculateexperience(int index){
int cyear,cmonth,cday;
getcurrentyear(&cyear,&cmonth,&cday);
int years=cyear-employees[index].joinyear;
if(cmonth<employees[index].joinmonth){
years--;
}
return years;
}

int validdepartment(char *dept){
if(strcmp(dept,"it")==0||strcmp(dept,"hr")==0||strcmp(dept,"finance")==0||strcmp(dept,"marketing")==0||strcmp(dept,"operations")==0){
return 1;
}
return 0;
}

int validdesignation(char *desig){
if(strcmp(desig,"intern")==0||strcmp(desig,"junior")==0||strcmp(desig,"senior")==0||strcmp(desig,"manager")==0||strcmp(desig,"director")==0){
return 1;
}
return 0;
}

void addemployee(){
printf("enter employee name: ");
scanf("%s",employees[count].name);
employees[count].empid=100+count;
printf("enter department (it/hr/finance/marketing/operations): ");
scanf("%s",employees[count].department);
if(!validdepartment(employees[count].department)){
printf("invalid department!\n");
return;
}
printf("enter designation (intern/junior/senior/manager/director): ");
scanf("%s",employees[count].designation);
if(!validdesignation(employees[count].designation)){
printf("invalid designation!\n");
return;
}
printf("enter salary: ");
scanf("%f",&employees[count].salary);
printf("enter joining date (day month year): ");
scanf("%d %d %d",&employees[count].joinday,&employees[count].joinmonth,&employees[count].joinyear);
printf("enter phone number: ");
scanf("%s",employees[count].phone);
printf("enter email: ");
scanf("%s",employees[count].email);
employees[count].yearsinrole=0;
printf("employee added successfully! employee id: %d\n",employees[count].empid);
count++;
}

void displayemployee(int index){
printf("employee id: %d\n",employees[index].empid);
printf("name: %s\n",employees[index].name);
printf("department: %s\n",employees[index].department);
printf("designation: %s\n",employees[index].designation);
printf("salary: $%.2f\n",employees[index].salary);
printf("joining date: %d-%d-%d\n",employees[index].joinday,employees[index].joinmonth,employees[index].joinyear);
printf("phone: %s\n",employees[index].phone);
printf("email: %s\n",employees[index].email);
printf("years of experience: %d\n",calculateexperience(index));
}

void displayall(){
if(count==0){
printf("no employees found!\n");
return;
}
for(int i=0;i<count;i++){
printf("\n--- employee %d ---\n",i+1);
displayemployee(i);
}
}

void searchbydepartment(){
char dept[20];
printf("enter department to search: ");
scanf("%s",dept);
int found=0;
printf("\nemployees in %s department:\n",dept);
for(int i=0;i<count;i++){
if(strcmp(employees[i].department,dept)==0){
displayemployee(i);
printf("\n");
found=1;
}
}
if(!found){
printf("no employees found in %s department\n",dept);
}
}

void searchbydesignation(){
char desig[20];
printf("enter designation to search: ");
scanf("%s",desig);
int found=0;
printf("\nemployees with designation %s:\n",desig);
for(int i=0;i<count;i++){
if(strcmp(employees[i].designation,desig)==0){
displayemployee(i);
printf("\n");
found=1;
}
}
if(!found){
printf("no employees found with designation %s\n",desig);
}
}

void searchbyexperience(){
int minyears;
printf("enter minimum years of experience: ");
scanf("%d",&minyears);
int found=0;
printf("\nemployees with %d+ years experience:\n",minyears);
for(int i=0;i<count;i++){
if(calculateexperience(i)>=minyears){
displayemployee(i);
printf("\n");
found=1;
}
}
if(!found){
printf("no employees found with %d+ years experience\n",minyears);
}
}

void departmentsalarystats(){
char depts[5][20]={"it","hr","finance","marketing","operations"};
for(int d=0;d<5;d++){
float total=0;
int deptcount=0;
float maxsal=0;
float minsal=999999;
for(int i=0;i<count;i++){
if(strcmp(employees[i].department,depts[d])==0){
total+=employees[i].salary;
deptcount++;
if(employees[i].salary>maxsal) maxsal=employees[i].salary;
if(employees[i].salary<minsal) minsal=employees[i].salary;
}
}
if(deptcount>0){
printf("\n--- %s department ---\n",depts[d]);
printf("total employees: %d\n",deptcount);
printf("average salary: $%.2f\n",total/deptcount);
printf("max salary: $%.2f\n",maxsal);
printf("min salary: $%.2f\n",minsal);
}
}
}

void applyappraisal(){
int empid;
int performance;
printf("enter employee id: ");
scanf("%d",&empid);
int index=-1;
for(int i=0;i<count;i++){
if(employees[i].empid==empid){
index=i;
break;
}
}
if(index==-1){
printf("employee not found!\n");
return;
}
printf("enter performance rating (1-10): ");
scanf("%d",&performance);
float increment;
if(performance>=9){
increment=15;
}
else if(performance>=7){
increment=10;
}
else if(performance>=5){
increment=7;
}
else{
increment=5;
}
float raise=employees[index].salary*increment/100;
employees[index].salary+=raise;
employees[index].yearsinrole=0;
printf("appraisal applied! %.0f%% increment ($%.2f)\n",increment,raise);
printf("new salary: $%.2f\n",employees[index].salary);
}

void promotioneligible(){
printf("\nemployees eligible for promotion (3+ years in current role):\n");
int found=0;
for(int i=0;i<count;i++){
int exp=calculateexperience(i);
if(exp-employees[i].yearsinrole>=3){
displayemployee(i);
printf("\n");
found=1;
}
}
if(!found){
printf("no employees eligible for promotion\n");
}
}

int main(){
int choice;
while(1){
printf("\n=== employee record system ===\n");
printf("1. add employee\n");
printf("2. display all employees\n");
printf("3. search by department\n");
printf("4. search by designation\n");
printf("5. search by experience\n");
printf("6. department salary statistics\n");
printf("7. apply annual appraisal\n");
printf("8. show promotion eligible employees\n");
printf("9. exit\n");
printf("enter choice: ");
scanf("%d",&choice);
switch(choice){
case 1: addemployee(); break;
case 2: displayall(); break;
case 3: searchbydepartment(); break;
case 4: searchbydesignation(); break;
case 5: searchbyexperience(); break;
case 6: departmentsalarystats(); break;
case 7: applyappraisal(); break;
case 8: promotioneligible(); break;
case 9: return 0;
default: printf("invalid choice!\n");
}
}
return 0;
}
