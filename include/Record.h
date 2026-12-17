#ifndef RECORD_H
#define RECORD_H

#include <string>

class Record {
protected:
    int id;
    double amount;
    std::string description;
    std::string category; // All, Groceries, Transportation, Entertainment, etc.

private:
    static int nextId;

public:
    Record(
        double amount, 
        const std::string& description, 
        const std::string& category
    );
    Record(
        int id, 
        double amount, 
        const std::string& description, 
        const std::string& category
    );
    virtual ~Record() = default;

    int getId() const;

    double getAmount() const;
    void setAmount(double new_amount);
    
    std::string getDescription() const;
    void setDescription(const std::string& new_description);

    std::string getCategory() const;
    void setCategory(const std::string& new_category);
};

#endif