#include <iostream>

using namespace std;

class Sudoku
{
private:
    int grid[9][9];

public:
    Sudoku()
    {
        int temp[9][9] =
        {
            {3,0,6,5,0,8,4,0,0},
            {5,2,0,0,0,0,0,0,0},
            {0,8,7,0,0,0,0,3,1},
            {0,0,3,0,1,0,0,8,0},
            {9,0,0,8,6,3,0,0,5},
            {0,5,0,0,9,0,6,0,0},
            {1,3,0,0,0,0,2,5,0},
            {0,0,0,0,0,0,0,7,4},
            {0,0,5,2,0,6,3,0,0}
        };

        for(int i=0;i<9;i++)
        {
            for(int j=0;j<9;j++)
            {
                grid[i][j]=temp[i][j];
            }
        }
    }

    void display()
    {
        cout<<"\nSolved Sudoku\n\n";

        for(int i=0;i<9;i++)
        {
            for(int j=0;j<9;j++)
            {
                cout<<grid[i][j]<<" ";
            }
            cout<<endl;
        }
    }

    bool isSafe(int row,int col,int num)
    {
        for(int x=0;x<9;x++)
        {
            if(grid[row][x]==num)
                return false;
        }

        for(int x=0;x<9;x++)
        {
            if(grid[x][col]==num)
                return false;
        }

        int startRow=row-row%3;
        int startCol=col-col%3;

        for(int i=0;i<3;i++)
        {
            for(int j=0;j<3;j++)
            {
                if(grid[startRow+i][startCol+j]==num)
                    return false;
            }
        }

        return true;
    }

    bool solve()
    {
        int row,col;
        bool empty=false;

        for(row=0;row<9;row++)
        {
            for(col=0;col<9;col++)
            {
                if(grid[row][col]==0)
                {
                    empty=true;
                    goto FOUND;
                }
            }
        }

FOUND:

        if(!empty)
            return true;

        for(int num=1;num<=9;num++)
        {
            if(isSafe(row,col,num))
            {
                grid[row][col]=num;

                if(solve())
                    return true;

                grid[row][col]=0;
            }
        }

        return false;
    }
};

int main()
{
    Sudoku game;

    cout<<"Original Sudoku contains 0 as empty cells.\n";

    if(game.solve())
    {
        game.display();
    }
    else
    {
        cout<<"No Solution Exists.";
    }

    return 0;
}