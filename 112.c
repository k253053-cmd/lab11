#include<stdio.h>
#include<string.h>
#include<time.h>

struct transaction{
char type[20];
float amount;
char date[20];
};

struct account{
int accno;
char name[50];
char acctype[20];
float balance;
float minbalance;
float interestrate;
char creationdate[20];
char lasttransdate[20];
struct transaction history[100];
int transcount;
};

struct account accounts[100];
int count=0;

void getcurrentdate(char *datestr){
time_t t=time(NULL);
struct tm tm=*localtime(&t);
sprintf(datestr,"%02d-%02d-%04d",tm.tm_mday,tm.tm_mon+1,tm.tm_year+1900);
}

void setaccounttype(int index,char *type){
strcpy(accounts[index].acctype,type);
if(strcmp(type,"savings")==0){
accounts[index].minbalance=1000;
accounts[index].interestrate=4;
}
else if(strcmp(type,"current")==0){
accounts[index].minbalance=5000;
accounts[index].interestrate=0;
}
else if(strcmp(type,"fixed")==0){
accounts[index].minbalance=10000;
accounts[index].interestrate=7;
}
}

void createaccount(){
printf("enter account holder name: ");
scanf("%s",accounts[count].name);
accounts[count].accno=1000+count;
printf("enter account type (savings/current/fixed): ");
char type[20];
scanf("%s",type);
if(strcmp(type,"savings")!=0 && strcmp(type,"current")!=0 && strcmp(type,"fixed")!=0){
printf("invalid account type!\n");
return;
}
setaccounttype(count,type);
printf("enter initial deposit (minimum $%.2f): ",accounts[count].minbalance);
scanf("%f",&accounts[count].balance);
if(accounts[count].balance<accounts[count].minbalance){
printf("initial deposit must be at least $%.2f\n",accounts[count].minbalance);
return;
}
getcurrentdate(accounts[count].creationdate);
getcurrentdate(accounts[count].lasttransdate);
accounts[count].transcount=0;
strcpy(accounts[count].history[0].type,"deposit");
accounts[count].history[0].amount=accounts[count].balance;
getcurrentdate(accounts[count].history[0].date);
accounts[count].transcount=1;
printf("account created successfully! account number: %d\n",accounts[count].accno);
count++;
}

int findaccount(int accno){
for(int i=0;i<count;i++){
if(accounts[i].accno==accno){
return i;
}
}
return -1;
}

void deposit(){
int accno;
float amount;
printf("enter account number: ");
scanf("%d",&accno);
int index=findaccount(accno);
if(index==-1){
printf("account not found!\n");
return;
}
printf("enter deposit amount: ");
scanf("%f",&amount);
if(amount<=0){
printf("invalid amount!\n");
return;
}
accounts[index].balance+=amount;
getcurrentdate(accounts[index].lasttransdate);
int t=accounts[index].transcount;
strcpy(accounts[index].history[t].type,"deposit");
accounts[index].history[t].amount=amount;
getcurrentdate(accounts[index].history[t].date);
accounts[index].transcount++;
printf("deposit successful! new balance: $%.2f\n",accounts[index].balance);
}

void withdraw(){
int accno;
float amount;
printf("enter account number: ");
scanf("%d",&accno);
int index=findaccount(accno);
if(index==-1){
printf("account not found!\n");
return;
}
printf("enter withdrawal amount: ");
scanf("%f",&amount);
if(amount<=0){
printf("invalid amount!\n");
return;
}
if(accounts[index].balance-amount<accounts[index].minbalance){
printf("cannot withdraw! minimum balance of $%.2f required\n",accounts[index].minbalance);
return;
}
accounts[index].balance-=amount;
getcurrentdate(accounts[index].lasttransdate);
int t=accounts[index].transcount;
strcpy(accounts[index].history[t].type,"withdrawal");
accounts[index].history[t].amount=amount;
getcurrentdate(accounts[index].history[t].date);
accounts[index].transcount++;
printf("withdrawal successful! new balance: $%.2f\n",accounts[index].balance);
}

void displayaccount(int index){
printf("account number: %d\n",accounts[index].accno);
printf("name: %s\n",accounts[index].name);
printf("account type: %s\n",accounts[index].acctype);
printf("balance: $%.2f\n",accounts[index].balance);
printf("minimum balance: $%.2f\n",accounts[index].minbalance);
printf("interest rate: %.2f%%\n",accounts[index].interestrate);
printf("creation date: %s\n",accounts[index].creationdate);
printf("last transaction: %s\n",accounts[index].lasttransdate);
}

void displayall(){
if(count==0){
printf("no accounts found!\n");
return;
}
for(int i=0;i<count;i++){
printf("\n--- account %d ---\n",i+1);
displayaccount(i);
}
}

void viewtransactions(){
int accno;
printf("enter account number: ");
scanf("%d",&accno);
int index=findaccount(accno);
if(index==-1){
printf("account not found!\n");
return;
}
printf("\n--- transaction history for account %d ---\n",accno);
for(int i=0;i<accounts[index].transcount;i++){
printf("%d. %s: $%.2f on %s\n",i+1,accounts[index].history[i].type,accounts[index].history[i].amount,accounts[index].history[i].date);
}
}

void applyinterest(){
int accno;
printf("enter account number: ");
scanf("%d",&accno);
int index=findaccount(accno);
if(index==-1){
printf("account not found!\n");
return;
}
float interest=accounts[index].balance*accounts[index].interestrate/100;
accounts[index].balance+=interest;
getcurrentdate(accounts[index].lasttransdate);
int t=accounts[index].transcount;
strcpy(accounts[index].history[t].type,"interest");
accounts[index].history[t].amount=interest;
getcurrentdate(accounts[index].history[t].date);
accounts[index].transcount++;
printf("interest of $%.2f applied! new balance: $%.2f\n",interest,accounts[index].balance);
}

int main(){
int choice;
while(1){
printf("\n=== bank account management ===\n");
printf("1. create account\n");
printf("2. deposit\n");
printf("3. withdraw\n");
printf("4. view account details\n");
printf("5. view all accounts\n");
printf("6. view transaction history\n");
printf("7. apply interest\n");
printf("8. exit\n");
printf("enter choice: ");
scanf("%d",&choice);
switch(choice){
case 1: createaccount(); break;
case 2: deposit(); break;
case 3: withdraw(); break;
case 4:{
int accno;
printf("enter account number: ");
scanf("%d",&accno);
int index=findaccount(accno);
if(index==-1){
printf("account not found!\n");
}else{
displayaccount(index);
}
break;
}
case 5: displayall(); break;
case 6: viewtransactions(); break;
case 7: applyinterest(); break;
case 8: return 0;
default: printf("invalid choice!\n");
}
}
return 0;
}
