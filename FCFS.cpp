#include<iostream>
using namespace std;
struct store{
    int arrival_time;
    int cpu_time;
    char process[5];
};
int main(){
    int i,j,n;
    cout<<"Enter the value of n\n"<<endl;
    cin>>n;
    struct store s[n],temp;
    for(i=0;i<n;i++){
        // s[i].process[i]='Pi'; 
        cout<<"enter the processor and arrival time and cpu_time and the processor\n";
        cin>>s[i].process>>s[i].arrival_time>>s[i].cpu_time;

    }
    for(i=0;i<n;i++){
        for(j=i;j<n;j++){
            if(s[i].arrival_time>s[j].arrival_time){
                temp=s[i];
                s[i]=s[j];
                s[j]=temp;
            }
        }
    }
    cout<<"process\tAT\tCPUT\tCT\tTAT\tWT"<<endl;
    int CT_1=0;
    for(i=0;i<n;i++){
        int CT=s[i].cpu_time+CT_1;
        CT_1=CT;
        int TAT=CT-s[i].arrival_time;
        int WT=TAT-s[i].cpu_time;
        cout<<s[i].process<<"\t"<<s[i].arrival_time<<"\t"<<s[i].cpu_time<<"\t"<<CT<<"\t"<<TAT<<"\t"<<WT<<endl;
    }
    }

    



