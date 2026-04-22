#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>
#include<fcntl.h>

int a=1000;

typedef struct st
{
    int password,acc;
    char name[20];
    float money;
    struct st *next;
}bank;

void create(bank **p);
int check(void);
void view(bank *p);
void search_acc(bank *p);
void search_user(bank *p);
void mod_user(bank *p);
void reset(bank *p);
int check_acc(bank *p);
void check_balance(bank *p,int num);
void withdraw(bank *p,int num);
void deposit(bank *p,int num);
void delete_acc(bank **p);
void load(bank **p);
void save(bank *p);
void lock_file(int fd);
void unlock_file(int fd);

FILE *fp;

int main()
{
    bank *header=0;
    int op1,op2,op22,op3,c=0,accnum,count=0;

    load(&header);

    while(1){
        printf("\n.....BANK MANAGEMENT SYSTEM..........\n\n");
        printf("1. Admin Login\n");
        printf("2. Customer Login\n");
        printf("3. Create Account\n");
        printf("4. Exit\n");
        printf("Enter choice : ");
        scanf("%d",&op1);

        switch(op1){

            case 1:
                while(1){
                    int r=check();
                    if(r==0){
                        c++;
                        if(c==2){
                            printf("Invalid password\n");
                            exit(0);
                        }
                        else
                            printf("Try again\n");
                    }
                    else{
                        c=0;
                        break;
                    }
                }

                printf("\n1.View\n2.Search\n3.Delete\n4.Reset\n5.Modify\n6.Exit\n");
                scanf("%d",&op2);

                switch(op2){
                    case 1: view(header); break;
                    case 2:
                        printf("1.Acc No\n2.Name\n");
                        scanf("%d",&op22);
                        if(op22==1) search_acc(header);
                        else search_user(header);
                        break;
                    case 3: delete_acc(&header); save(header); break;
                    case 4: reset(header); save(header); break;
                    case 5: mod_user(header); save(header); break;
                    case 6: exit(0);
                }
                break;

            case 2:
                while(1){
                    int r=check_acc(header);
                    if(r==0){
                        printf("Invalid account\n");
                    }
                    else{
                        accnum=r;
                        break;
                    }
                }

                do{
                    printf("\n1.Balance\n2.Deposit\n3.Withdraw\n4.Reset\n5.Logout\n");
                    scanf("%d",&op3);

                    switch(op3){
                        case 1: check_balance(header,accnum); count++; break;
                        case 2: deposit(header,accnum); save(header); count++; break;
                        case 3: withdraw(header,accnum); save(header); count++; break;
                        case 4: reset(header); save(header); count++; break;
                        case 5: count=0; break;
                    }
                }while(count);
                break;

            case 3:
                create(&header);
                save(header);
                break;

            case 4:
                exit(0);
        }
    }
}

void lock_file(int fd)
{
    struct flock lock;
    lock.l_type = F_WRLCK;
    lock.l_whence = SEEK_SET;
    lock.l_start = 0;
    lock.l_len = 0;
    fcntl(fd, F_SETLKW, &lock);
}

void unlock_file(int fd)
{
    struct flock lock;
    lock.l_type = F_UNLCK;
    lock.l_whence = SEEK_SET;
    lock.l_start = 0;
    lock.l_len = 0;
    fcntl(fd, F_SETLK, &lock);
}

void load(bank **p)
{
    bank *new;
    fp=fopen("data.txt","r");

    if(fp==NULL)
        return;

    while(1){
        new=malloc(sizeof(bank));

        if(fscanf(fp,"%d %s %d %f",
                  &new->acc,
                  new->name,
                  &new->password,
                  &new->money)!=4)
        {
            free(new);
            break;
        }

        new->next=NULL;

        if(*p==NULL)
            *p=new;
        else{
            bank *last=*p;
            while(last->next)
                last=last->next;
            last->next=new;
        }

        if(a < new->acc)
            a=new->acc;
    }

    fclose(fp);
}

void save(bank *p)
{
    int fd = open("data.txt", O_WRONLY | O_CREAT | O_TRUNC, 0666);

    lock_file(fd);

    fp = fdopen(fd, "w");

    while(p){
        fprintf(fp,"%d %s %d %f\n",
                p->acc,
                p->name,
                p->password,
                p->money);
        p=p->next;
    }

    fclose(fp);
    unlock_file(fd);
}

void create(bank **p)
{
    bank *new = malloc(sizeof(bank));

    a++;
    new->acc=a;

    printf("Enter name: ");
    scanf("%s",new->name);

    printf("Enter password: ");
    scanf("%d",&new->password);

    printf("Enter amount: ");
    scanf("%f",&new->money);

    new->next=NULL;

    if(*p==NULL)
        *p=new;
    else{
        bank *last=*p;
        while(last->next)
            last=last->next;
        last->next=new;
    }
}

void deposit(bank *p,int num)
{
    int amount;
    printf("Enter amount: ");
    scanf("%d",&amount);

    while(p){
        if(p->acc==num){
            p->money+=amount;
            printf("Deposit success\n");
            return;
        }
        p=p->next;
    }
}

void withdraw(bank *p,int num)
{
    int amount;
    printf("Enter amount: ");
    scanf("%d",&amount);

    while(p){
        if(p->acc==num){
            if(p->money<amount){
                printf("Insufficient balance\n");
                return;
            }
            p->money-=amount;
            printf("Withdraw success\n");
            return;
        }
        p=p->next;
    }
}

void check_balance(bank *p,int num)
{
    while(p){
        if(p->acc==num){
            printf("ACC : %d\n",p->acc);
            printf("NAME : %s\n",p->name);
            printf("BALANCE : %f\n",p->money);
        }
        p=p->next;
    }
}

int check_acc(bank *p)
{
    int a;
    printf("Enter acc no : ");
    scanf("%d",&a);

    while(p){
        if(p->acc==a)
            return a;
        p=p->next;
    }
    return 0;
}

void view(bank *p)
{
    while(p){
        printf("%d %s %f\n",p->acc,p->name,p->money);
        p=p->next;
    }
}

void delete_acc(bank **p)
{
    int a;
    printf("Enter acc no : ");
    scanf("%d",&a);

    bank *del=*p,*prev;

    while(del){
        if(del->acc==a){
            if(*p==del)
                *p=del->next;
            else
                prev->next=del->next;

            free(del);
            printf("Deleted\n");
            return;
        }
        prev=del;
        del=del->next;
    }
}

void search_acc(bank *p)
{
    int a;
    printf("Enter acc: ");
    scanf("%d",&a);

    while(p){
        if(p->acc==a)
            printf("%d %s %f\n",p->acc,p->name,p->money);
        p=p->next;
    }
}

void search_user(bank *p)
{
    char a[20];
    printf("Enter name: ");
    scanf("%s",a);

    while(p){
        if(strcmp(p->name,a)==0)
            printf("%d %s %f\n",p->acc,p->name,p->money);
        p=p->next;
    }
}

void reset(bank *p)
{
    int a,pass;
    printf("Enter acc : ");
    scanf("%d",&a);

    while(p){
        if(p->acc==a){
            printf("Enter new password : ");
            scanf("%d",&pass);
            p->password=pass;
        }
        p=p->next;
    }
}

void mod_user(bank *p)
{
    int acc;
    char name[20];

    printf("Enter acc : ");
    scanf("%d",&acc);

    printf("Enter new name : ");
    scanf("%s",name);

    while(p){
        if(p->acc==acc)
            strcpy(p->name,name);
        p=p->next;
    }
}

int check(void)
{
    int n;
    printf("Enter admin password : ");
    scanf("%d",&n);

    if(n==1234)
        return 1;

    return 0;
}
