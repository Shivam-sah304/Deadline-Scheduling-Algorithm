#include<iostream>
#include<queue>
#include<map>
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
    int priority;
};
int main(){
    int i,j,n;
    //Taking the number of processor
    cout<<"Enter the value of n"<<endl;
    cin>>n;
    struct store s[n],temp;
    for(i=0;i<n;i++){
        // s[i].process[i]='Pi'; 
        cout<<"Enter the name,arrival time,cpu time and priority of processor\n";
        s[i].completed=0;
        cin>>s[i].process>>s[i].arrival_time>>s[i].cpu_time>>s[i].priority;

    }
    //initally putting the remaing time equal to the cpu_time 
    for(i=0;i<n;i++){
        s[i].remainig=s[i].cpu_time;
    }
    //Sorting in asceindig order on the basic of the arrival time
    for(i=0;i<n;i++){
        for(j=i+1;j<n;j++){
            if(s[i].arrival_time>s[j].arrival_time){
                temp=s[i];
                s[i]=s[j];
                s[j]=temp;
            }
        }
    }
    
    //initalizing these variable equal to zero
    int current_time=0;
    int completed_processes=0;
    int quantum=4;
    float total_TAT=0;
    float total_WT=0;
    int visited[20]={0};
    //In this map we make priority as a key and the queue value as the 
    //processor with same priority
    map<int,queue<int>>ready_queue;

   while(completed_processes<n){
    for(i=0;i<n;i++){
        if(s[i].arrival_time<=current_time&&!s[i].completed&&!visited[i]){
            ready_queue[s[i].priority].push(i);
            visited[i]=1;
        }
    }
//This is apply if there no any process  exist then
    if(ready_queue.empty()){
        int next_arrival=-1;
        for(i=0;i<n;i++){
            if(s[i].completed==0){
                next_arrival=s[i].arrival_time;
                break;
            }
        }
        if(next_arrival!=-1){
            current_time=next_arrival;
        }
        continue;
    }
     
    auto it=ready_queue.begin();
    int highest_priority=it->first;
    int index=it->second.front();
    it->second.pop();

    if(it->second.empty()){
        ready_queue.erase(it);
    }
    int execution_time=min(s[index].remainig,quantum);
    current_time=current_time+execution_time;
    s[index].remainig-=execution_time;

    //If any process arrive
    for(i=0;i<n;i++){
        if(s[i].arrival_time<= current_time&&!s[i].completed&&!visited[i]){
            ready_queue[s[i].priority].push(i);
            visited[i]=1;
        }
    }
    if(s[index].remainig==0){
        s[index].CT = current_time;
        s[index].TAT = s[index].CT - s[index].arrival_time;
        s[index].WT = s[index].TAT - s[index].cpu_time;
        total_TAT+=s[index].TAT;
        total_WT+=s[index].WT;
        completed_processes++;
        s[index].completed=1;
    }
    else{
        ready_queue[s[index].priority].push(index);
    }


   }

    cout<<"Pid\tAT\tP\tCPUT\tCT\tTAT\tWT\n";
    for(i=0;i<n;i++){
        cout<<s[i].process<<"\t"
        <<s[i].arrival_time<<"\t"
        <<s[i].priority<<"\t"
        <<s[i].cpu_time<<"\t"
        <<s[i].CT<<"\t"
        <<s[i].TAT<<"\t"
        <<s[i].WT<<"\n";
    }
    //Calculating the average TAT and WT
    cout<<"Average TAT is "<<total_TAT/n<<endl;
    cout<<"Average WT is "<<total_WT/n<<endl;

    }

    


