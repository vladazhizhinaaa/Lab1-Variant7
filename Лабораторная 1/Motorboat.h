#ifndef MOTORBOAT_H
#define MOTORBOAT_H

#include "Ship.h"

class Motorboat : public Ship {
private:
    std::string purpose_;
    std::string material_;
    std::string performance_;
    double speed_;
    int capacity_;

public:
    Motorboat();

    Motorboat(std::string purpose,
        std::string material,
        std::string performance,
        double speed, int capacity);

    Motorboat(const Motorboat& other);
    ~Motorboat() override;

    std::string getPurpose() const;
    std::string getMaterial() const;
    std::string getPerformance() const;
    double getSpeed() const;
    int getCapacity() const;

    void setPurpose(std::string value);
    void setMaterial(std::string value);
    void setPerformance(std::string value);
    void setSpeed(double value);
    void setCapacity(int value);

    Motorboat& operator=(const Motorboat& other);

    void input() override;
    void print() const override;
    void save(std::ostream& out) const override;
    void load(std::istream& in) override;
    int getType() const override;
    Ship* clone() const override;
};

#endif
