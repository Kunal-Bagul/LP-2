import java.util.*;

class Node {
    int[][] state;
    int g,h;
    int x,y;
    Node parent;
    Node(int[][] state,int g,int x, int y,Node parent,int[][] goal)
    {
        this.state = state;
        this.g = g;
        this.x = x;
        this.y = y;
        this.parent = parent;
        this.h = manhattan(state,goal);
    }

    int f()
    {
        return g+h;
    }

    static int manhattan(int[][] curr, int[][] goal)
    {
        int dist = 0;
        for(int i=0;i<3;i++)
        {
            for(int j=0;j<3;j++)
            {
                int val = curr[i][j];
                if(val != 0)
                {
                    for(int r=0;r<3;r++)
                    {
                        for(int c=0;c<3;c++)
                        {
                            if(goal[r][c] == val)
                            {
                                dist += Math.abs(i-r) + Math.abs(j-c);
                            }
                        }
                    }
                }
            }
        }
        return dist;
    }

    String key()
    {
        StringBuilder sb = new StringBuilder();
        for(int[] row : state)
        {
            for(int v : row)
            {
                sb.append(v);
            }
        }
        return sb.toString();
    }

}

public class AStar8Puzzle {
    static int[][] goal;
    static int[] dx = {-1,1,0,0};
    static int[] dy = {0,0,-1,1};

    static boolean valid(int x, int y)
    {
        return x >= 0 && y >= 0 && x < 3 && y < 3;
    }

    static void printNode(Node n)
    {
        System.out.println("Current State");
        for(int[] row : n.state){
            for(int v : row)
                System.out.print(v+" ");
            System.out.println();
        }
        System.out.println("g="+n.g+", h="+n.h+", f="+n.f());    
    }
    static void printPath(Node node)
    {
        if(node == null) return;
        printPath(node.parent);
        printNode(node);
    }

    public static void solve(int[][] inital,int sx,int sy)
    {
        PriorityQueue<Node> open = new PriorityQueue<>(Comparator.comparingInt(Node::f));
         
        Set<String> closed = new HashSet<>();
         int iteration = 0;
         
         Node start = new Node(inital,0,sx,sy,null,goal);
         open.add(start);
         while(!open.isEmpty())
         {
            Node curr = open.poll();
            iteration++;
            if(curr.h == 0)
            {
                System.out.println("GOAL STATE REACHED");
                System.out.println("Total ietration:"+iteration);
                printPath(curr);
                return;
            }

            closed.add(curr.key());

            for(int i=0;i<4;i++)
            {
                int nx = curr.x + dx[i];
                int ny = curr.y + dy[i];

                if(valid(nx,ny))
                {
                    int[][] newState = new int[3][3];
                    for(int r=0;r<3;r++)
                    {
                        newState[r] = curr.state[r].clone();
                    }

                    newState[curr.x][curr.y] = newState[nx][ny];
                    newState[nx][ny] = 0;

                    Node child = new Node(newState,curr.g+1,nx,ny,curr,goal);

                    if(!closed.contains(child.key()))
                    {
                        open.add(child);
                    }


                }
            }


         }
         System.out.println("Solution not found.");

    }

    public static void main(String[] args)
    {
        Scanner sc = new Scanner(System.in);
        int[][] start = new int[3][3];
        goal = new int[3][3];
       int zx=0,zy=0;
       System.out.println("Enter the inital state:");
       for(int i=0;i<3;i++)
       {
            for(int j=0;j<3;j++)
            {
                start[i][j] = sc.nextInt();
                if(start[i][j] == 0)
                {
                    zx = i;
                    zy = j;
                }
            }
       }

       System.out.println("Enter the goal state");
       for(int i=0;i<3;i++)
       {
            for(int j=0;j<3;j++)
            {
                goal[i][j] = sc.nextInt();
            }
       }

       solve(start,zx,zy);
       sc.close();
        

    }

}