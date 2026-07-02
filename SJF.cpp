#include<iostream>
using namespace std;
struct store{
    int arrival_time;
    int cpu_time;
    char process[5];
    int completed;
    int CT;
    int TAT;
    int WT;
};
int main(){
    int i,j,n;
    cout<<"Enter the value of n\n"<<endl;
    cin>>n;
    struct store s[n],temp;
    for(i=0;i<n;i++){
        // s[i].process[i]='Pi'; 
        cout<<"enter the processor time and cpu_time and the processor\n";
        s[i].completed=0;
        cin>>s[i].arrival_time>>s[i].cpu_time>>s[i].process;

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
    int current_time=0;
    int completed_processes=0;

    float total_TAT=0;
    float total_WT=0;

    while(completed_processes<n){
        int shortest=-1;
        for(i=0;i<n;i++){
            if(s[i].arrival_time<=current_time&&s[i].completed==0){
                if(shortest==-1||s[i].cpu_time<s[shortest].cpu_time){
                    shortest=i;
                    
                }
            }
        }
        if(shortest == -1){
    current_time++;
    continue;
} 
        current_time +=s[shortest].cpu_time;
        

        s[shortest].CT = current_time;
        s[shortest].TAT =
            s[shortest].CT - s[shortest].arrival_time;

        s[shortest].WT =
            s[shortest].TAT - s[shortest].cpu_time;

        total_TAT += s[shortest].TAT;
        total_WT += s[shortest].WT;

        s[shortest].completed = 1;
        completed_processes++;

    }

    cout<<"Pid\tAT\tCPUT\tCT\tTAT\tWT\n";
    for(i=0;i<n;i++){
        cout<<s[i].process<<"\t"
        <<s[i].arrival_time<<"\t"
        <<s[i].cpu_time<<"\t"
        <<s[i].CT<<"\t"
        <<s[i].TAT<<"\t"
        <<s[i].WT<<"\n";
    }

    }

    


