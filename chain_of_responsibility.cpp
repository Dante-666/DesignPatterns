#include <iostream>
#include <memory>

using namespace std;

enum class FeatureFlag
{
    DEV,
    STAGE,
    PROD
};

FeatureFlag global = FeatureFlag::DEV;

class EndpointSelector
{
protected:
    std::unique_ptr<EndpointSelector> next = nullptr;
public:
    virtual ~EndpointSelector() = default;
    void setNext(std::unique_ptr<EndpointSelector>&& next)
    {
        if (this->next)
            this->next->setNext(std::move(next));
        else
            this->next = std::move(next);
    }
    virtual const string handle() = 0;
};

class DevEndpointSelector : public EndpointSelector
{
public:
    const string handle() override
    {
        if (global == FeatureFlag::DEV)
        {
            string endPoint = "DevEndpoint";
            cout << endPoint << endl;
            return endPoint;
        }
        else if(next)
        {
            return next->handle();
        }
        return "";
    }
};

class StageEndpointSelector : public EndpointSelector
{
public:
    const string handle() override
    {
        if (global == FeatureFlag::STAGE)
        {
            string endPoint = "StageEndpoint";
            cout << endPoint << endl;
            return endPoint;
        }
        else if (next)
        {
            return next->handle();
        }
        return "";
    }
};

class ProdEndpointSelector : public EndpointSelector
{
public:
    const string handle() override
    {
        if (global == FeatureFlag::PROD)
        {
            string endPoint = "ProdEndpoint";
            cout << endPoint << endl;
            return endPoint;
        }
        else if (next)
        {
            return next->handle();
        }
        return "";
    }
};

int main()
{
    unique_ptr<DevEndpointSelector> dEndpoint = make_unique<DevEndpointSelector>();
    {
        unique_ptr<StageEndpointSelector> sEndpoint = make_unique<StageEndpointSelector>();
        dEndpoint->setNext(std::move(sEndpoint));
    }
    {
        unique_ptr<ProdEndpointSelector> pEndpoint = make_unique<ProdEndpointSelector>();
        dEndpoint->setNext(std::move(pEndpoint));
    }

    dEndpoint->handle();

    global = FeatureFlag::STAGE;
    dEndpoint->handle();

    global = FeatureFlag::PROD;
    dEndpoint->handle();

    return 0;
}