#include <iostream>
#include <vector>
 
using namespace std;
 
// Abstraction (interface)
class Notifier
{
public:
    void send()
    {
        cout << "Base notify" << endl;
    }
};
 
class BaseDecorator
{
    Notifier notifier;
public:
    BaseDecorator() {}
    BaseDecorator(const Notifier& notifier) : notifier{notifier} {}
 
    virtual void send()
    {
        notifier.send();
    }
};

// Since all decorators inherit from BaseDecorator,
// we can initialize any decorator with any
// Also if we use references and initialize them in the
// constructor, we can avoid dealing with pointers
class SMSDecorator : public BaseDecorator
{
    BaseDecorator& deco;
public:
    SMSDecorator(BaseDecorator& obj) : deco{obj} {}
 
    virtual void send()
    {
        deco.send();
        cout << "SMS notify" << endl;
    }
};
 
class FacebookDecorator : public BaseDecorator
{
    BaseDecorator& deco;
public:
    FacebookDecorator(BaseDecorator& obj) : deco{obj} {}
 
    virtual void send()
    {
        deco.send();
        cout << "Facebook notify" << endl;
    }
};
 
int main()
{
    Notifier notifier;
    BaseDecorator b_deco(notifier);

    SMSDecorator s_deco(b_deco);
    s_deco.send();
    cout << endl;
 
    FacebookDecorator f_deco(s_deco);
    f_deco.send();
    cout << endl;

    return 0;
}