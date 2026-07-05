

#include "Trailblazer.h"
#include "TrailblazerGraphics.h"
#include "TrailblazerTypes.h"
#include "TrailblazerPQueue.h"
#include "random.h"
using namespace std;

void bla (Loc start,
    Loc end,
    Grid<info> &blu, Grid<double>& world,
    double costFn(Loc from, Loc to, Grid<double>& world),
    double heuristic(Loc start, Loc end, Grid<double>& world)) {
    Vector<Loc> ans;

    TrailblazerPQueue<Loc> x;

    blu[start.row][start.col].c = 0;
    blu[start.row][start.col].d = heuristic(start,end, world);
    x.enqueue(start, blu[start.row][start.col].d);
    while (!x.isEmpty()) {
        Loc curr = x.dequeueMin();
        blu[curr.row][curr.col].c = 1;
        colorCell(world, curr, GREEN);
        if (curr == end) return;


        for (int i = -1; i < 2; i++) {
            for (int j = -1; j < 2; j++) {
                if (i == 0 && j == 0) continue;
                Loc newLoc = makeLoc(curr.row + i, curr.col + j);
                if (world.inBounds(newLoc.row, newLoc.col)) {
                    if (blu[newLoc.row][newLoc.col].c == -1) {
                        blu[newLoc.row][newLoc.col].c = 0;
                        blu[newLoc.row][newLoc.col].d = blu[curr.row][curr.col].d + costFn(curr, newLoc, world);
                        blu[newLoc.row][newLoc.col].p = curr;
                        colorCell(world, newLoc, YELLOW);
                        x.enqueue(newLoc, blu[newLoc.row][newLoc.col].d + heuristic(newLoc, end, world));
                    }
                    else if(blu[newLoc.row][newLoc.col].c == 0 && (blu[newLoc.row][newLoc.col].d > blu[curr.row][curr.col].d + costFn(curr, newLoc, world))){
                        blu[newLoc.row][newLoc.col].d = blu[curr.row][curr.col].d + costFn(curr, newLoc, world);
                        blu[newLoc.row][newLoc.col].p = curr;
                        x.decreaseKey(newLoc, blu[newLoc.row][newLoc.col].d+ heuristic(newLoc, end, world));
                    }
                }
            
            }
        
        }
    
    }

    return;
}





/* Function: shortestPath
 * 
 * Finds the shortest path between the locations given by start and end in the
 * specified world.	 The cost of moving from one edge to the next is specified
 * by the given cost function.	The resulting path is then returned as a
 * Vector<Loc> containing the locations to visit in the order in which they
 * would be visited.	If no path is found, this function should report an
 * error.
 */
Vector<Loc>
shortestPath(Loc start,
             Loc end,
             Grid<double>& world,
             double costFn(Loc from, Loc to, Grid<double>& world),
    double heuristic(Loc start, Loc end, Grid<double>& world)) {
    
    Loc dummy;
    dummy.row = -1;
    dummy.col = -1;
    Vector<Loc> ans;
    Grid<info> blu(world.numRows(), world.numCols());

    for (int i = 0; i < world.numRows(); i++) {
        for (int j = 0; j < world.numCols(); j++) {
            blu[i][j].c = -1;
            blu[i][j].d = INFINITY;
            blu[i][j].p = dummy;
        }
    }
    bla(start, end, blu, world, costFn, heuristic);

   while (end != dummy) {
       ans.push_back(end);
       end = blu[end.row][end.col].p;
   }
   reverse(ans.begin(), ans.end());
    return ans;
}

void make_set(Loc a, Map<Loc, Loc>& parent, Map<Loc, int> &size, int &count) {   
    parent[a] = a;
    size[a] = 1;
    count++;
}
Loc find_set(Loc a, Map<Loc, Loc>& parent) {
    if (a.row == parent[a].row && a.col == parent[a].col) return a;
    return parent[a] = find_set(parent[a], parent);
}
void union_sets(Loc a, Loc b, Map<Loc, Loc>& parent, Map<Loc, int> &size, int &count) {
    a = find_set(a, parent);
    b = find_set(b, parent);
    if (a != b) {
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        count--;
    }
 
}

Set<Edge> createMaze(int numRows, int numCols) {


    Set<Edge> bla;
    Set<Edge> ans;
    Map<Loc, Loc> parent;
    Map<Loc, int> size;
    int count = 0;

    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j < numCols; j++) {
            Loc x = makeLoc(i, j);
            make_set(x, parent, size, count);
            if (j + 1 < numCols) {
                Loc y = makeLoc(i, j + 1);
                bla.add(makeEdge(x, y));
            }

            if (i+1 < numRows) {
                Loc z = makeLoc(i + 1, j);
                bla.add(makeEdge(x, z));
            }
        
        }
    }


    TrailblazerPQueue<Edge> blu;
    for (Edge c : bla) {
        blu.enqueue(c, randomReal(0, 1));
    }

    while (count > 1) {
        Edge curr = blu.dequeueMin();
        Loc a = curr.start;
        Loc b = curr.end;
        if (find_set(a, parent) != find_set(b, parent)) {
            union_sets(a, b, parent, size, count);
            ans.add(curr);
        }
    
    }

    return ans;
}
