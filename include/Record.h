#ifndef RECORD_H
#define RECORD_H

class Record {
protected:
    int id;
    double amount;

private:
    static int nextId;

public:
    explicit Record(double amount);
    virtual ~Record() = default;

    double getAmount() const;
    void setAmount(double amount);

    int getId() const;
};

#endif