#ifndef SAILBOAT_H
#define SAILBOAT_H

#include "Ship.h"

class Sailboat : public Ship {
private:
    std::string sailType_;
    std::string name_;
    std::string purpose_;
    double length_;
    double speed_;
    int crew_;

public:
    Sailboat();

    Sailboat(std::string sailType,
        std::string name, std::string purpose,
        double length, double speed, int crew);

    Sailboat(const Sailboat& other);
    ~Sailboat() override;

    std::string getSailType() const;
    std::string getName() const;
    std::string getPurpose() const;
    double getLength() const;
    double getSpeed() const;
    int getCrew() const;

    void setSailType(std::string value);
    void setName(std::string value);
    void setPurpose(std::string value);
    void setLength(double value);
    void setSpeed(double value);
    void setCrew(int value);

    Sailboat& operator=(const Sailboat& other);

    void input() override;
    void print() const override;
    void save(std::ostream& out) const override;
    void load(std::istream& in) override;
    int getType() const override;
    Ship* clone() const override;
};

#endif
