#pragma once
#include <cassert>
#include <vector>
#include <iostream>
#include <random>
#include <list>
#include "Observable.hpp"

enum orientation { UP, DOWN, LEFT, RIGHT };

class spectacle : public Observable<spectacle*> {
private:
    int xlen;
    int ylen;
    bool full;
    int score;
    std::vector<std::vector<int>> rect;

    void mergeList(std::list<int>& line);
    void left(void);
    void right(void);
    void up(void);
    void down(void);

public:
    void spectracleInit(const int x, const int y);
    void isFull();
    bool isGameOver(void) const;
    void ecrireSpectacle(void);
    void newchiffre(void);
    bool oneMove(orientation o);

    // 给 Vue 和 Grille 读取状态用的接口
    int getCell(int x, int y) const { return this->rect[x][y]; }
    int getScore() const { return this->score; }
    int getXlen() const { return this->xlen; }
    int getYlen() const { return this->ylen; }
};