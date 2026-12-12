#include <gtkmm.h>
#include <cstdlib>
#include <ctime>
#include "modele.hpp"
#include "vue.hpp"

int main(int argc, char *argv[])
{
    std::srand(std::time(nullptr));

    auto app = Gtk::Application::create();
    spectacle *m = new spectacle();
    m->spectracleInit(11, 11);
    m->newchiffre();
    m->newchiffre();

    int ret = app->make_window_and_run<Vue>(argc, argv, m);
    delete m;
    return ret;
}