#ifndef EXCEPTION_H
#define EXCEPTION_H

#include <iostream>
#include <string>

class Exception { // classe abstraite
    private : 
    const std::string message;

    Exception(const Exception&) = delete;
    Exception& operator=(const Exception&) = delete;
    public : 
    Exception(const std::string& msg) : message(msg) {}
    virtual const std::string& getMessage() const { return message; }
};
class ExceptionGrave : public Exception {// Exception qui arrête le programme (ex : une carte à un attribut erroné)
    public : 
    ExceptionGrave(const std::string& msg) : Exception(msg) {}
    const std::string& getMessage() const override { return "Exception Grave, fin du programme: " + Exception::getMessage(); }
};

class ExceptionRetry : public Exception {// Exception qui permet de réessayer (ex : Le jouer essaye de placer une carte à un endroit où il n'a pas le droit)
    public : 
    ExceptionRetry(const std::string& msg) : Exception(msg) {}
    const std::string& getMessage() const override { return "Exception, veuillez réessayer : " + Exception::getMessage(); }
};

#endif