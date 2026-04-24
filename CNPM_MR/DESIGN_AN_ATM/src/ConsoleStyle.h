#ifndef CONSOLE_STYLE_H
#define CONSOLE_STYLE_H

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>

namespace ConsoleStyle {
    inline void line(char ch = '=', int width = 60) {
        std::cout << std::string(width, ch) << std::endl;
    }

    inline void blank() {
        std::cout << std::endl;
    }

    inline void title(const std::string& text) {
        blank();
        line('=', 60);
        std::cout << "        " << text << std::endl;
        line('=', 60);
    }

    inline void section(const std::string& text) {
        blank();
        line('-', 60);
        std::cout << "  " << text << std::endl;
        line('-', 60);
    }

    inline void menuItem(int number, const std::string& text) {
        std::cout << "  [" << number << "] " << text << std::endl;
    }

    inline void menuExit(const std::string& text) {
        std::cout << "  [0] " << text << std::endl;
    }

    inline void prompt(const std::string& text) {
        std::cout << ">> " << text;
    }

    inline void success(const std::string& text) {
        std::cout << "[SUCCESS] " << text << std::endl;
    }

    inline void error(const std::string& text) {
        std::cout << "[ERROR] " << text << std::endl;
    }

    inline void warning(const std::string& text) {
        std::cout << "[WARNING] " << text << std::endl;
    }

    inline void info(const std::string& text) {
        std::cout << "[INFO] " << text << std::endl;
    }

    inline std::string money(double amount) {
        std::ostringstream oss;
        oss << "$" << std::fixed << std::setprecision(2) << amount;
        return oss.str();
    }
}

#endif