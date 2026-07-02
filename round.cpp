#include<iostream>
#include<queue>
using namespace std;
struct store{
    int arrival_time;
    int cpu_time;
    char process[5];
    int completed;
    int CT; 
    int TAT;
    int WT;
    int remainig;
};
int main(){
    int i,j,n;
    queue<int> q;
    cout<<"Enter the value of n"<<endl;
    cin>>n;
    struct store s[n],temp;
    for(i=0;i<n;i++){
        // s[i].process[i]='Pi'; 
        cout<<"Enter the name,arrival time and cpu time of processor\n";
        s[i].completed=0;
        cin>>s[i].process>>s[i].arrival_time>>s[i].cpu_time;

    }
    for(i=0;i<n;i++){
        s[i].remainig=s[i].cpu_time;
    }
    for(i=0;i<n;i++){
        for(j=i+1;j<n;j++){
            if(s[i].arrival_time>s[j].arrival_time){
                temp=s[i];
                s[i]=s[j];
                s[j]=temp;
            }
        }
    }
    
    int current_time=0;
    int completed_processes=0;
    int quantum=4;
    float total_TAT=0;
    float total_WT=0;
    int visited[20]={0};
    q.push(0);
    visited[0]=1;
    

   while(completed_processes<n){

    if(q.empty()) {
            for(i = 0; i < n; i++) {
                if(!s[i].completed) {
                    current_time = s[i].arrival_time; // Advance clock to next arrival
                    q.push(i);
                    visited[i] = 1;
                    break;
                }
            }
        }
    int index=q.front();
    q.pop();
    if(s[index].remainig<=quantum){
        current_time=current_time+s[index].remainig;
        s[index].completed=1;
        s[index].CT=current_time;
        s[index].TAT=s[index].CT-s[index].arrival_time;
        s[index].WT=s[index].TAT-s[index].cpu_time;
        completed_processes++;
        for(i = 0; i < n; i++){
                if(s[i].arrival_time <= current_time && !s[i].completed && !visited[i]){
                    q.push(i);
                    visited[i] = 1;
                }
            }

    }
    else{
        current_time=current_time+quantum;
        s[index].remainig=s[index].remainig-quantum;
        for(i = 0; i < n; i++){
                if(s[i].arrival_time <= current_time && !s[i].completed && !visited[i]){
                    q.push(i);
                    visited[i] = 1;
                }
            }
        q.push(index);
    }
    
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

    


