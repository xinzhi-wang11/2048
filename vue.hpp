#pragma once
#include <gtkmm.h>
#include <string>
#include "modele.hpp"
#include "Observateur.hpp"
#include "controleur.hpp"
#include "Grille.hpp"

class Vue : public Gtk::Window, public Observateur<spectacle*> {
protected:
    spectacle *modele;
    Controleur ctrl;

    Gtk::Box vbox{Gtk::Orientation::VERTICAL};
    Gtk::Box hbox{Gtk::Orientation::HORIZONTAL};

    Gtk::Label scoreLabel{"Score: 0"};
    Grille grille;

    Gtk::Button bLeft;
    Gtk::Button bRight;
    Gtk::Button bUp;
    Gtk::Button bDown;
    Gtk::Button bclose;

public:
    Vue(spectacle *m)
        : modele(m),
          ctrl(m),
          grille(m),
          bLeft("Left"),
          bRight("Right"),
          bUp("Up"),
          bDown("Down"),
          bclose("Close")
    {
        set_title("2048");

        // 注册当前 Vue 为 modele 的观察者
        modele->ajouterObservateur(this);

        // 防止按钮抢走方向键焦点
        bLeft.set_focusable(false);
        bRight.set_focusable(false);
        bUp.set_focusable(false);
        bDown.set_focusable(false);
        bclose.set_focusable(false);

        // 组装水平按钮栏
        hbox.append(bLeft);
        hbox.append(bUp);
        hbox.append(bDown);
        hbox.append(bRight);
        hbox.append(bclose);

        // 组装垂直主布局并放入窗口
        vbox.append(scoreLabel);
        vbox.append(grille);
        vbox.append(hbox);
        set_child(vbox);

        // 连接按钮信号（经由 Controleur 修改 Modèle）
        bLeft.signal_clicked().connect([this]()  { ctrl.actionMove(LEFT); });
        bRight.signal_clicked().connect([this]() { ctrl.actionMove(RIGHT); });
        bUp.signal_clicked().connect([this]()    { ctrl.actionMove(UP); });
        bDown.signal_clicked().connect([this]()  { ctrl.actionMove(DOWN); });
        bclose.signal_clicked().connect(sigc::mem_fun(*this, &Vue::close));

        // 绑定键盘方向键事件（TD 第 7 页写法）
        auto key_controller = Gtk::EventControllerKey::create();
        key_controller->signal_key_pressed().connect(
            sigc::mem_fun(*this, &Vue::on_key_pressed), false);
        add_controller(key_controller);

        // 初始刷新一次视图
        this->update(modele);
    }

    void close() {
        Gtk::Window::close();
    }

    bool on_key_pressed(const int keyval, const int keycode,
                        const Gdk::ModifierType state)
    {
        switch (keyval) {
            case GDK_KEY_Left:  ctrl.actionMove(LEFT);  return true;
            case GDK_KEY_Right: ctrl.actionMove(RIGHT); return true;
            case GDK_KEY_Up:    ctrl.actionMove(UP);    return true;
            case GDK_KEY_Down:  ctrl.actionMove(DOWN);  return true;
            default:            return false;
        }
    }

    // 实现 Observateur 接口：模型变化时自动被调用
    void update(spectacle* const &info) override {
        if (info->isGameOver()) {
            scoreLabel.set_text("Game Over! Final Score: " + std::to_string(info->getScore()));
        } else {
            scoreLabel.set_text("Score: " + std::to_string(info->getScore()));
        }
        grille.queue_draw();
    }

    virtual ~Vue() {}
};