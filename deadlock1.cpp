#include<iostream>
using namespace std;
int main(){

int n=5,r=3,i,j,k;
int alloc[5][3]={
    {0,0,1},
    {3,0,0},
    {1,0,1},
    {2,3,2},
    {0,0,3}

};
int max[5][3]={
    {7,6,3},
    {3,2,2},
    {8,0,2},
    {2,1,2},
    {5,2,3}

};
int avail[3]={2,3,2};
int f[n],ans[n],ind=0;

for(i=0;i<n;i++){
    f[i]=0;

}
 int need[n][r];
for(i=0;i<n;i++){
    for(j=0;j<r;j++){
        need[i][j]=max[i][j]-alloc[i][j];

    }
}
for(i=0;i<n;i++){
    for(j=0;j<r;j++){
        cout<<need[i][j]<<"\t";
    }
    cout<<endl;
}
for(k=0;k<n;k++){
    for(i=0;i<n;i++){
        if(f[i]==0){
            int flag=0;
            for(j=0;j<r;j++){
                if(need[i][j]>avail[j]){
                    flag=1;
                    break;
                }
            }
            if(flag==0){
                ans[ind++]=i;
                for(j=0;j<r;j++){
                    avail[j]+=alloc[i][j];

                }
                f[i]=1;
            }
        }
    }
}
cout<<"The safe sequence is : \n";
for(i=0;i<n;i++){
    cout<<"P->"<<ans[i]<<"\t";

}

}
