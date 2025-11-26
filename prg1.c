//Binary

#include <stdio.h>
int main() {
    int n, i, key, low, high, mid;
    printf("Enter number of elements: ");
    scanf("%d", &n);
    int a[n];
    printf("Enter %d elements (sorted): ", n);
    for(i=0;i<n;i++) scanf("%d", &a[i]);
    printf("Enter element to search: ");
    scanf("%d", &key);
    low = 0; high = n-1;
    while(low <= high) {
        mid = (low + high)/2;
        if(a[mid] == key) {
            printf("Element found at position %d\n", mid+1);
            return 0;
        }
        else if(a[mid] < key) low = mid + 1;
        else high = mid - 1;
    }
    printf("Element not found\n");
    return 0;
}

//Quicksort

#include <stdio.h>
void quicksort(int a[], int low, int high) {
    if(low < high) {
        int i=low, j=high, pivot=a[low], temp;
        while(i<j) {
            while(a[i]<=pivot && i<=high) i++;
            while(a[j]>pivot) j--;
            if(i<j) { temp=a[i]; a[i]=a[j]; a[j]=temp; }
        }
        a[low]=a[j];
        a[j]=pivot;
        quicksort(a,low,j-1);
        quicksort(a,j+1,high);
    }
}
int main() {
    int n,i;
    printf("Enter number of elements: ");
    scanf("%d",&n);
    int a[n];
    printf("Enter %d elements: ",n);
    for(i=0;i<n;i++) scanf("%d",&a[i]);
    quicksort(a,0,n-1);
    printf("Sorted elements: ");
    for(i=0;i<n;i++) printf("%d ",a[i]);
    return 0;
}

//strassen

#include <stdio.h>
int main() {
    int a[2][2], b[2][2], c[2][2];
    int p1,p2,p3,p4,p5,p6,p7,i,j;
    printf("Enter elements of matrix A (2x2): ");
    for(i=0;i<2;i++) for(j=0;j<2;j++) scanf("%d",&a[i][j]);
    printf("Enter elements of matrix B (2x2): ");
    for(i=0;i<2;i++) for(j=0;j<2;j++) scanf("%d",&b[i][j]);

    p1 = (a[0][0]+a[1][1])*(b[0][0]+b[1][1]);
    p2 = (a[1][0]+a[1][1])*b[0][0];
    p3 = a[0][0]*(b[0][1]-b[1][1]);
    p4 = a[1][1]*(b[1][0]-b[0][0]);
    p5 = (a[0][0]+a[0][1])*b[1][1];
    p6 = (a[1][0]-a[0][0])*(b[0][0]+b[0][1]);
    p7 = (a[0][1]-a[1][1])*(b[1][0]+b[1][1]);

    c[0][0]=p1+p4-p5+p7;
    c[0][1]=p3+p5;
    c[1][0]=p2+p4;
    c[1][1]=p1+p3-p2+p6;

    printf("Result matrix:\n");
    for(i=0;i<2;i++){
        for(j=0;j<2;j++) printf("%d ",c[i][j]);
        printf("\n");
    }
    return 0;
}

//prims

#include <stdio.h>
#define INF 999
int main() {
    int n, cost[10][10], visited[10]={0}, min, a,b,u,v,i,j,ne=1,total=0;
    printf("Enter number of vertices: ");
    scanf("%d",&n);
    printf("Enter cost matrix:\n");
    for(i=1;i<=n;i++)
        for(j=1;j<=n;j++) {
            scanf("%d",&cost[i][j]);
            if(cost[i][j]==0) cost[i][j]=INF;
        }
    visited[1]=1;
    while(ne<n) {
        for(i=1,min=INF;i<=n;i++)
            for(j=1;j<=n;j++)
                if(cost[i][j]<min && visited[i])
                { min=cost[i][j]; a=u=i; b=v=j; }
        if(!visited[v]) {
            printf("Edge %d: (%d,%d) cost=%d\n",ne++,a,b,min);
            total+=min;
            visited[b]=1;
        }
        cost[a][b]=cost[b][a]=INF;
    }
    printf("Minimum cost = %d\n",total);
    return 0;
}

//kruskal

#include <stdio.h>
int find(int parent[], int i) {
    while(parent[i]) i=parent[i];
    return i;
}
int uni(int parent[], int i, int j) {
    if(i!=j) { parent[j]=i; return 1; }
    return 0;
}
int main() {
    int n, cost[10][10], parent[10]={0};
    int i,j,a,b,u,v,min,mincost=0,ne=1;
    printf("Enter number of vertices: ");
    scanf("%d",&n);
    printf("Enter cost matrix:\n");
    for(i=1;i<=n;i++)
        for(j=1;j<=n;j++) {
            scanf("%d",&cost[i][j]);
            if(cost[i][j]==0) cost[i][j]=999;
        }
    while(ne<n) {
        for(i=1,min=999;i<=n;i++)
            for(j=1;j<=n;j++)
                if(cost[i][j]<min) { min=cost[i][j]; a=u=i; b=v=j; }
        u=find(parent,u); v=find(parent,v);
        if(uni(parent,u,v)) {
            printf("Edge %d: (%d,%d) cost=%d\n",ne++,a,b,min);
            mincost+=min;
        }
        cost[a][b]=cost[b][a]=999;
    }
    printf("Minimum cost = %d\n",mincost);
    return 0;
}

//allpair

#include <stdio.h>
#define INF 999
int main() {
    int n,i,j,k;
    printf("Enter number of vertices: ");
    scanf("%d",&n);
    int a[10][10];
    printf("Enter adjacency matrix:\n");
    for(i=0;i<n;i++)
        for(j=0;j<n;j++) {
            scanf("%d",&a[i][j]);
            if(a[i][j]==0 && i!=j) a[i][j]=INF;
        }
    for(k=0;k<n;k++)
        for(i=0;i<n;i++)
            for(j=0;j<n;j++)
                if(a[i][j]>a[i][k]+a[k][j])
                    a[i][j]=a[i][k]+a[k][j];
    printf("Shortest path matrix:\n");
    for(i=0;i<n;i++){
        for(j=0;j<n;j++)
            printf("%d ", a[i][j]);
        printf("\n");
    }
    return 0;
}

//nqueen

#include <stdio.h>
int board[10], n;
int place(int row,int col){
    for(int i=1;i<=row-1;i++)
        if(board[i]==col || abs(board[i]-col)==abs(i-row))
            return 0;
    return 1;
}
void print(){
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++)
            printf(board[i]==j ? "Q " : ". ");
        printf("\n");
    }
    printf("\n");
}
void queen(int row){
    for(int col=1;col<=n;col++)
        if(place(row,col)){
            board[row]=col;
            if(row==n) print();
            else queen(row+1);
        }
}
int main(){
    printf("Enter number of queens: ");
    scanf("%d",&n);
    queen(1);
    return 0;
}

//heap

#include <stdio.h>
void heapify(int a[], int n, int i) {
    int largest=i, l=2*i+1, r=2*i+2;
    if(l<n && a[l]>a[largest]) largest=l;
    if(r<n && a[r]>a[largest]) largest=r;
    if(largest!=i){
        int t=a[i]; a[i]=a[largest]; a[largest]=t;
        heapify(a,n,largest);
    }
}
void heapSort(int a[], int n){
    for(int i=n/2-1;i>=0;i--) heapify(a,n,i);
    for(int i=n-1;i>0;i--){
        int t=a[0]; a[0]=a[i]; a[i]=t;
        heapify(a,i,0);
    }
}
int main(){
    int n;
    printf("Enter number of elements: ");
    scanf("%d",&n);
    int a[n];
    printf("Enter elements: ");
    for(int i=0;i<n;i++) scanf("%d",&a[i]);
    heapSort(a,n);
    printf("Sorted array: ");
    for(int i=0;i<n;i++) printf("%d ",a[i]);
    return 0;
}

//tsp

#include <stdio.h>
#define INF 999
int n, cost[10][10], visited[10], minCost=0;

void tsp(int city) {
    visited[city]=1;
    printf("%d -> ",city+1);
    int next= -1, min=INF;
    for(int i=0;i<n;i++)
        if(!visited[i] && cost[city][i]!=0 && cost[city][i]<min){
            min=cost[city][i];
            next=i;
        }
    if(next==-1) {
        minCost += cost[city][0];
        printf("1\nTotal Cost = %d\n", minCost);
        return;
    }
    minCost += min;
    tsp(next);
}
int main(){
    printf("Enter number of cities: ");
    scanf("%d",&n);
    printf("Enter cost matrix:\n");
    for(int i=0;i<n;i++)
        for(int j=0;j<n;j++) scanf("%d",&cost[i][j]);
    for(int i=0;i<n;i++) visited[i]=0;
    printf("Path: ");
    tsp(0);
    return 0;
}

//knapsack

#include <stdio.h>
void knapsack(int n, float w[], float p[], float cap){
    float x[20]={0}, tp=0, u=cap;
    int i,j;
    float ratio[20], temp;
    for(i=0;i<n;i++) ratio[i]=p[i]/w[i];
    for(i=0;i<n-1;i++)
        for(j=i+1;j<n;j++)
            if(ratio[i]<ratio[j]){
                temp=ratio[i]; ratio[i]=ratio[j]; ratio[j]=temp;
                temp=w[i]; w[i]=w[j]; w[j]=temp;
                temp=p[i]; p[i]=p[j]; p[j]=temp;
            }
    for(i=0;i<n;i++){
        if(w[i]>u) break;
        else { x[i]=1.0; tp+=p[i]; u-=w[i]; }
    }
    if(i<n) x[i]=u/w[i];
    tp+=x[i]*p[i];
    printf("Maximum profit = %.2f\n",tp);
}
int main(){
    int n,i; float w[20],p[20],cap;
    printf("Enter number of items: ");
    scanf("%d",&n);
    printf("Enter weights: ");
    for(i=0;i<n;i++) scanf("%f",&w[i]);
    printf("Enter profits: ");
    for(i=0;i<n;i++) scanf("%f",&p[i]);
    printf("Enter capacity: ");
    scanf("%f",&cap);
    knapsack(n,w,p,cap);
    return 0;
}