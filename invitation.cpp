#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX 20
#define VISIT_DURATION 15

struct Relative {
    int id;
    char name[50];
    int x, y;
    int start, end;
    int visited;
};

struct Relative r[MAX];
double graph[MAX][MAX];
int n = 0;

int bestPath[MAX];
int currentPath[MAX];
int bestCount = 0;

/* ---------- TIME FUNCTIONS ---------- */
int convertToMinutes(int h,int m,char p[]) {
    if(strcmp(p,"PM")==0 && h!=12) h+=12;
    if(strcmp(p,"AM")==0 && h==12) h=0;
    return h*60+m;
}

void printTime(int t) {
    int h=t/60;
    int m=t%60;
    char p[3];
    if(h>=12) strcpy(p,"PM");
    else strcpy(p,"AM");
    if(h>12) h-=12;
    if(h==0) h=12;
    printf("%02d:%02d %s",h,m,p);
}

/* ---------- DISTANCE ---------- */
double dist(int x1,int y1,int x2,int y2) {
    return sqrt((x2-x1)*(x2-x1) + (y2-y1)*(y2-y1));
}

/* ---------- BUILD GRAPH ---------- */
void buildGraph() {
    for(int i=0;i<n;i++)
        for(int j=0;j<n;j++)
            graph[i][j]=dist(r[i].x,r[i].y,r[j].x,r[j].y);
}

/* ---------- ADD RELATIVE ---------- */
void addRelative() {
    int count;
    printf("Enter number of relatives to add: ");
    scanf("%d",&count);
    getchar();
    for(int k=0;k<count;k++) {
        printf("\nEntering Relative %d:\n", k+1);
        if(n>=MAX) {
            printf("Maximum relative limit reached.\n");
            return;
        }
        int sh,sm,eh,em;
        char sp[3],ep[3];

        printf("Enter Relative ID: "); scanf("%d",&r[n].id);
        getchar();
        printf("Enter Relative Name: "); scanf("%s",r[n].name);
        printf("Enter X coordinate: "); scanf("%d",&r[n].x);
        printf("Enter Y coordinate: "); scanf("%d",&r[n].y);
        printf("Start Time (HH MM AM/PM): "); scanf("%d %d %s",&sh,&sm,sp);
        printf("End Time (HH MM AM/PM): "); scanf("%d %d %s",&eh,&em,ep);

        r[n].start = convertToMinutes(sh,sm,sp);
        r[n].end = convertToMinutes(eh,em,ep);
        r[n].visited = 0;
        n++;

        printf("--------------------------------------------------------\n");
        printf("Relative Successfully Added!\n");
        printf("--------------------------------------------------------\n");
    }
}

/* ---------- DISPLAY ---------- */
void displayRelatives() {
    printf("\n========================================================\n");
    printf("                 LIST OF ALL RELATIVES\n");
    printf("========================================================\n");
    printf("---------------------------------------------------------------------------\n");
    printf("ID     Name        Coordinates        Availability Time       Status\n");
    printf("---------------------------------------------------------------------------\n");
    for(int i=0;i<n;i++) {
        printf("%-6d %-12s (%d , %d)       ", r[i].id, r[i].name, r[i].x, r[i].y);
        printTime(r[i].start); printf(" - "); printTime(r[i].end);
        printf("     %s\n", r[i].visited?"Visited":"Not Visited");
    }
    printf("---------------------------------------------------------------------------\n");
    printf("Total Relatives Registered : %d\n", n);
    printf("---------------------------------------------------------------------------\n");
}

/* ---------- DISTANCE FROM HOME ---------- */
void distanceFromHome() {
    printf("\n========================================================\n");
    printf("           DISTANCE FROM STARTING LOCATION (0,0)\n");
    printf("========================================================\n");
    printf("%-12s %-15s %s\n","Relative Name","Coordinates","Distance (units)");
    for(int i=0;i<n;i++) {
        printf("%-12s (%d , %d)         %.2lf\n", r[i].name,r[i].x,r[i].y,dist(0,0,r[i].x,r[i].y));
    }
    printf("--------------------------------------------------------\n");
}

/* ---------- DISTANCE MATRIX ---------- */
void distanceMatrix() {
    buildGraph();
    printf("\n========================================================\n");
    printf("                RELATIVE DISTANCE MATRIX\n");
    printf("========================================================\n");

    printf("            ");
    for(int i=0;i<n;i++) printf("%-12s",r[i].name);
    printf("\n");

    for(int i=0;i<n;i++) {
        printf("%-12s",r[i].name);
        for(int j=0;j<n;j++)
            printf("%-12.2lf",graph[i][j]);
        printf("\n");
    }
    printf("--------------------------------------------------------\n");
}

/* ---------- SORT RELATIVES ---------- */
void sortRelatives() {
    struct Relative temp;
    for(int i=0;i<n-1;i++)
        for(int j=i+1;j<n;j++)
            if(r[i].start>r[j].start) {
                temp=r[i]; r[i]=r[j]; r[j]=temp;
            }
    printf("Relatives sorted by availability time.\n");
}

/* ---------- GREEDY SCHEDULE ---------- */
void greedySchedule() {
    int cx=0,cy=0;
    int current=8*60;
    printf("\n========================================================\n");
    printf("             GREEDY VISIT SCHEDULING RESULT\n");
    printf("========================================================\n");
    printf("+------+----------------+----------------+----------+----------+----------------+\n");
    printf("| Step | From -> To      | Distance       | Arrival  | Departure| Relative Name   |\n");
    printf("+------+----------------+----------------+----------+----------+----------------+\n");

    for(int i=0;i<n;i++) r[i].visited=0;

    int step=1;
    for(int i=0;i<n;i++) {
        int travel=(int)ceil(dist(cx,cy,r[i].x,r[i].y));
        int arrival=current+travel;
        if(arrival<=r[i].end) {
            if(arrival<r[i].start) arrival=r[i].start;

            int leave=arrival+VISIT_DURATION;

            printf("| %-4d | (%d,%d)->(%d,%d)  | %-12.2lf | ",
                   step,cx,cy,r[i].x,r[i].y,(double)travel);
            printTime(arrival);
            printf(" | ");
            printTime(leave);
            printf(" | %-14s|\n", r[i].name);

            current=leave;
            cx=r[i].x; cy=r[i].y;
            r[i].visited=1;
            step++;
        }
    }

    // Return home
    double travel = dist(cx,cy,0,0);
    printf("| End  | (%d,%d)->(0,0)    | %-12.2lf |          |          | Return Home     |\n",cx,cy,travel);
    printf("+------+----------------+----------------+----------+----------+----------------+\n");
}

/* ---------- DFS ---------- */
void dfs(int current,int time,int visited[],int count) {
    if(count>bestCount) {
        bestCount=count;
        for(int i=0;i<count;i++) bestPath[i]=currentPath[i];
    }
    for(int i=0;i<n;i++) {
        if(!visited[i]) {
            int travel=(int)ceil(graph[current][i]);
            int arrival=time+travel;
            if(arrival<=r[i].end) {
                if(arrival<r[i].start) arrival=r[i].start;
                visited[i]=1;
                currentPath[count]=i;
                dfs(i,arrival+VISIT_DURATION,visited,count+1);
                visited[i]=0;
            }
        }
    }
}

/* ---------- DFS OPTIMAL ---------- */
void optimalScheduleDFS() {
    buildGraph();
    int visited[MAX]={0};
    bestCount=0;
    int start=8*60;

    for(int i=0;i<n;i++) {
        int arrival=start;
        if(arrival<r[i].start) arrival=r[i].start;
        if(arrival<=r[i].end) {
            visited[i]=1;
            currentPath[0]=i;
            dfs(i,arrival+VISIT_DURATION,visited,1);
            visited[i]=0;
        }
    }

    printf("\n========================================================\n");
    printf("            OPTIMAL VISIT PLAN USING DFS\n");
    printf("========================================================\n");
    printf("Maximum Relatives That Can Be Visited : %d\n", bestCount);
    printf("Optimal Visiting Order:\n");
    for(int i=0;i<bestCount;i++) {
        int idx=bestPath[i];
        printf("%d -> %-12s (%d,%d)\n", i+1,r[idx].name,r[idx].x,r[idx].y);
        r[idx].visited=1;
    }
}

/* ---------- SHOW VISITED / NOT VISITED ---------- */
void showVisitedNotVisited() {
    printf("\n========================================================\n");
    printf("                 VISITED RELATIVES\n");
    printf("========================================================\n");
    int vcount=0;
    for(int i=0;i<n;i++) if(r[i].visited) printf("%d. %s\n",++vcount,r[i].name);
    if(vcount==0) printf("No relatives visited yet.\n");

    printf("\n========================================================\n");
    printf("             RELATIVES NOT VISITED\n");
    printf("========================================================\n");
    int nvcount=0;
    for(int i=0;i<n;i++) if(!r[i].visited) { printf("%d. %s\n",++nvcount,r[i].name); }
    if(nvcount==0) printf("None\n");
}

/* ---------- SEARCH ---------- */
void searchRelative() {
    int id; printf("Enter Relative ID: "); scanf("%d",&id);
    for(int i=0;i<n;i++)
        if(r[i].id==id) {
            printf("Found %s at (%d,%d)\n",r[i].name,r[i].x,r[i].y);
            return;
        }
    printf("Relative not found\n");
}

/* ---------- STATISTICS ---------- */
void statistics() {
    int visitedCount=0;
    double totalDist=0;
    for(int i=0;i<n;i++) if(r[i].visited) visitedCount++;
    for(int i=0;i<n-1;i++) totalDist+=dist(r[i].x,r[i].y,r[i+1].x,r[i+1].y);
    printf("\n========================================================\n");
    printf("                 STATISTICS REPORT\n");
    printf("========================================================\n");
    printf("+-------------------------+-----------------+\n");
    printf("| Metric                  | Value           |\n");
    printf("+-------------------------+-----------------+\n");
    printf("| Total Relatives         | %-15d |\n",n);
    printf("| Relatives Visited       | %-15d |\n",visitedCount);
    printf("| Relatives Not Visited   | %-15d |\n",n-visitedCount);
    printf("| Approx. Avg Travel Dist | %-15.2lf |\n",totalDist/(visitedCount?visitedCount:1));
    printf("| Total Visits Completed  | %-15d |\n",visitedCount);
    printf("+-------------------------+-----------------+\n");
}

/* ---------- MAIN MENU ---------- */
int main() {
    int ch;

    // Display menu once
    printf("\n========================================================\n");
    printf("                     INVITATION\n");
    printf("========================================================\n");
    printf("1. Add Relative\n2. Display All Relatives\n3. Compute Distance from Home\n4. Generate Distance Matrix\n");
    printf("5. Sort Relatives by Availability Time\n6. Greedy Visit Schedule\n7. Optimal DFS Visit Schedule\n");
    printf("8. Show Visited / Not Visited Relatives\n9. Search Relative by ID\n10. Statistics Report\n11. Exit\n");
    printf("========================================================\n");

    while(1) {
        printf("Enter your choice: "); 
        scanf("%d",&ch);
        getchar(); // consume newline

        switch(ch) {
            case 1: addRelative(); break;
            case 2: displayRelatives(); break;
            case 3: distanceFromHome(); break;
            case 4: distanceMatrix(); break;
            case 5: sortRelatives(); break;
            case 6: greedySchedule(); break;
            case 7: optimalScheduleDFS(); break;
            case 8: showVisitedNotVisited(); break;
            case 9: searchRelative(); break;
            case 10: statistics(); break;
            case 11: exit(0);
            default: printf("Invalid choice\n");
        }
        // After every operation, only prompt for choice
    }

    return 0;
}
