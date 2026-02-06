#include <iostream>
using namespace std;

class Transport
{

    public:
    virtual void deliver() const = 0;
    virtual ~Transport() = default;

};

class Truck : public Transport
{
    void deliver() const override
    {
        cout<<"Truck delivering"<<endl;
    }
};

class Ship : public Transport
{
    void deliver() const override
    {
        cout<<"Ship delivering"<<endl;
    }
};

class TransportFactory
{
    public:
    virtual Transport* createTransport() const = 0;
    virtual ~TransportFactory() = default;
};

class TruckFactory : public TransportFactory
{
    public:
    Transport* createTransport() const override
    {
        return new Truck();
    }
};

class ShipFactory : public TransportFactory
{
    public:
    Transport* createTransport() const override
    {
        return new Ship();
    }
};

int main()
{
    TransportFactory* factory = new ShipFactory();
    Transport* transport = factory->createTransport();
    transport->deliver();

    delete transport;
    delete factory;
    return 0;
}

