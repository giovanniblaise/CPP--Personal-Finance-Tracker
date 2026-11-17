#ifndef RECORD_H
#define RECORD_H

#include <string>

class Record {
protected:
    int id;
    double amount;
    std::string description;

private:
    static int nextId;

public:
    Record(double amount, const std::string& description);
    virtual ~Record() = default;

    int getId() const;

    double getAmount() const;
    void setAmount(double new_amount);
    
    std::string getDescription() const;
    void setDescription(const std::string& new_description);
};

#endif