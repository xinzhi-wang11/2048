#include "modele.hpp"
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <list>
#include <vector>
void spectacle::spectracleInit(const int x, const int y)
{
    assert(x>0 && y>0);
    this->xlen = x;
    this->ylen = y;
    this->full = 0;
    this->score =0;
    this->rect.resize(x);
    for(auto &i : this->rect)
        i.resize(y);
    for(auto &i : this->rect)
        for(auto &j : i)
            j = 0;
}
void spectacle::isFull()
{
    for (auto &i : this->rect)
        for (auto &j : i)
            if (j == 0) {
                this->full = false;
                return;
            }
    this->full = true;
}
bool spectacle::isGameOver(void) const
{
    for (int i = 0; i < this->xlen; i++)
    {
        for (int j = 0; j < this->ylen; j++)
        {
            // 1. 还有空格，没结束
            if (this->rect[i][j] == 0)
                return false;
            // 2. 和下方格子相同，还能合并
            if (i + 1 < this->xlen && this->rect[i][j] == this->rect[i + 1][j])
                return false;
            // 3. 和右方格子相同，还能合并
            if (j + 1 < this->ylen && this->rect[i][j] == this->rect[i][j + 1])
                return false;
        }
    }
    return true;
}
void spectacle::ecrireSpectacle(void)
{
    for(auto i : this->rect)
    {
        for(auto j : i)
            std::cout<<((j)?1<<j: 0)<<" ";
        putchar('\n');
    }
    putchar('\n');
}
void spectacle::newchiffre(void)
{
    if (this->full)
        return;
    else
        while(1)
        {
            int x = rand()%this->xlen;
            int y = rand()%this->ylen;
            if(this->rect[x][y])
                continue;
            else
            {
                this->rect[x][y]=rand()%2+1;
                return;
            }
        }
}
void spectacle::mergeList(std::list<int>& line)
{
    line.remove(0);
    for (auto it = line.begin(); it != line.end(); ++it)
    {
        auto next_it = std::next(it);
        if (next_it != line.end() && *it == *next_it)
        {
            ++(*it);
            this->score += (1 << *it); 
            line.erase(next_it);
        }
    }
}
void spectacle::left(void)
{
    std::vector<std::list<int>> l(this->xlen);
    for(int i = 0; i<this->xlen; i++)
        for(auto j : this->rect[i])
            l[i].push_back(j);
    for(auto &i : l)
    {
        mergeList(i);
    }       
    for(int i = 0; i< this->xlen; i++)
    {
        std::fill(this->rect[i].begin(),this->rect[i].end(), 0);
        std::copy(l[i].begin(), l[i].end(), this->rect[i].begin());
    }
}
void spectacle::right(void)
{
    std::vector<std::list<int>> l(this->xlen);
    for (int i = 0; i < this->xlen; i++)
        for (auto it = this->rect[i].rbegin(); it != this->rect[i].rend(); ++it)
            l[i].push_back(*it);

    for (auto &i : l)
        mergeList(i);

    for (int i = 0; i < this->xlen; i++)
    {
        std::fill(this->rect[i].begin(), this->rect[i].end(), 0);
        std::copy(l[i].begin(), l[i].end(), this->rect[i].rbegin());
    }
}
void spectacle::up(void)
{
    int ylen = this->rect[0].size();
    std::vector<std::list<int>> l(ylen);
    for (int j = 0; j < ylen; j++)
        for (int i = 0; i < this->xlen; i++)
            l[j].push_back(this->rect[i][j]);

    for (auto &i : l)
        mergeList(i);

    for (int j = 0; j < ylen; j++)
    {
        for (int i = 0; i < this->xlen; i++)
            this->rect[i][j] = 0;

        int i = 0;
        for (auto val : l[j])
            this->rect[i++][j] = val;
    }
}
void spectacle::down(void)
{
    int ylen = this->rect[0].size();
    std::vector<std::list<int>> l(ylen);
    for (int j = 0; j < ylen; j++)
        for (int i = this->xlen - 1; i >= 0; i--)
            l[j].push_back(this->rect[i][j]);

    for (auto &i : l)
        mergeList(i);

    for (int j = 0; j < ylen; j++)
    {
        for (int i = 0; i < this->xlen; i++)
            this->rect[i][j] = 0;

        int i = this->xlen - 1;
        for (auto val : l[j])
            this->rect[i--][j] = val;
    }
}
bool spectacle::oneMove(orientation o)
{
    auto oldRect = this->rect;

    switch (o) {
        case UP  : this->up();    break;
        case DOWN: this->down();  break;
        case LEFT: this->left();  break;
        default  : this->right(); break;
    }

    if (this->rect != oldRect)
    {
        this->isFull();
        this->newchiffre();
        this->isFull();
    }

    bool over = this->isGameOver();
    this->notifierObservateurs(this); // 通知 Vue 更新界面
    return over;
}
