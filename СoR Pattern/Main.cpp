#include <iostream>
#include <string>

using namespace std;


class CreditRequest
{
    string name;

    int creditScore;
    double income;
    double debt;

    int age;


public:
    CreditRequest(string name, int creditScore, double income, double debt, int age)
    {
        this->name = name;
        this->creditScore = creditScore;
        this->income = income;
        this->debt = debt;
        this->age = age;
    }
    string GetName()
    {
        return name;
    }
    int GetCreditScore()
    {
        return creditScore;
    }
    double GetIncome()
    {
        return income;
    }
    double GetDebt()
    {
        return debt;
    }

    int GetAge()
    {
        return age;
    }
};

class CreditHandler abstract
{
protected:
    CreditHandler* Successor;
public:
    void SetHandler(CreditHandler* successor)
    {
        this->Successor = successor;
    }

    CreditHandler* GetHandler()
    {
        return Successor;
    }
    virtual void Handle(CreditRequest* request) = 0;
};

class AgeHandler : public CreditHandler
{
public:
    void Handle(CreditRequest* request) override
    {
        if (request->GetAge() < 18)
        {
            cout << "Credit denied for " << request->GetName() << ": age < 18\n";
        }
        else if (Successor != nullptr)
        {
            Successor->Handle(request);
        }
    }
};

class CreditScoreHandler : public CreditHandler
{
public:
    void Handle(CreditRequest* request) override
    {
        if (request->GetCreditScore() < 500)
        {
            cout << "Credit denied for " << request->GetName() << ": credit < 500/1000\n";
        }
        else if (Successor != nullptr)
        {
            Successor->Handle(request);
        }
    }
};

class DebtHandler : public CreditHandler
{
public:
    void Handle(CreditRequest* request) override
    {
        if (request->GetDebt() > request->GetIncome() * 0.5)
        {
            cout << "Credit denied for " << request->GetName() << ": debt over income\n";
        }
        else if (Successor != nullptr)
        {
            Successor->Handle(request);
        }
    }
};

class ManagerHandler : public CreditHandler
{
public:
    void Handle(CreditRequest* request) override
    {
        cout << "Credit approved for " << request->GetName() << endl;
    }
};

void Request(CreditHandler* handler, CreditRequest* request)
{
    handler->Handle(request);
}

int main()
{
    CreditHandler* ageHandler = new AgeHandler();
    CreditHandler* creditScoreHandler = new CreditScoreHandler();
    CreditHandler* debtHandler = new DebtHandler();
    CreditHandler* managerHandler = new ManagerHandler();

    ageHandler->SetHandler(creditScoreHandler);
    creditScoreHandler->SetHandler(debtHandler);
    debtHandler->SetHandler(managerHandler);



    CreditRequest* request1 = new CreditRequest("Artem", 985, 90000, 2000, 21);
    Request(ageHandler, request1);
    delete request1;


    CreditRequest* request2 = new CreditRequest("Ivan", 400, 10000, 500, 18);
    Request(ageHandler, request2);
    delete request2;


    CreditRequest* request3 = new CreditRequest("Olga", 650, 100000, 10000, 17);
    Request(ageHandler, request3);
    delete request3;

    CreditRequest* request4 = new CreditRequest("Petr", 650, 30000, 20000, 43);
    Request(ageHandler, request4);
    delete request4;

    delete ageHandler;
    delete creditScoreHandler;
    delete debtHandler;
    delete managerHandler;

    return 0;
}