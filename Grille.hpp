#pragma once
#include <gtkmm.h>
#include <string>
#include "modele.hpp"

class Grille : public Gtk::DrawingArea {
private:
    spectacle *modele;
    const int CoteCase = 80; // 每格边长 80 像素

public:
    Grille(spectacle *m) : modele(m) {
        this->set_draw_func(sigc::mem_fun(*this, &Grille::on_draw));
        this->set_size_request(modele->getYlen() * CoteCase,
                               modele->getXlen() * CoteCase);
    }

    virtual ~Grille() {}

protected:
    void on_draw(const Cairo::RefPtr<Cairo::Context>& cr,
                 const int width, const int height)
    {
        int rows = modele->getXlen();
        int cols = modele->getYlen();

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                int val = modele->getCell(i, j);
                double x = j * CoteCase;
                double y = i * CoteCase;

                // 1. 根据指数 val 设置方块背景色
                if (val == 0) {
                    cr->set_source_rgb(0.15, 0.15, 0.15); // 空格深灰
                } else {
                    double r = std::min(1.0, 0.2 + val * 0.07);
                    double g = std::max(0.2, 0.85 - val * 0.06);
                    double b = 0.25;
                    cr->set_source_rgb(r, g, b);
                }
                cr->rectangle(x, y, CoteCase, CoteCase);
                cr->fill();

                // 2. 绘制白色格子边框
                cr->set_source_rgb(1.0, 1.0, 1.0);
                cr->set_line_width(2.0);
                cr->rectangle(x, y, CoteCase, CoteCase);
                cr->stroke();

                // 3. 非零格子居中绘制数字 (1 << val)
                if (val != 0) {
                    std::string txt = std::to_string(1 << val);
                    cr->set_source_rgb(1.0, 1.0, 1.0);
                    cr->set_font_size(24.0);

                    Cairo::TextExtents ext;
                    cr->get_text_extents(txt, ext);
                    cr->move_to(x + (CoteCase - ext.width) / 2.0 - ext.x_bearing,
                                y + (CoteCase - ext.height) / 2.0 - ext.y_bearing);
                    cr->show_text(txt);
                }
            }
        }
    }
};