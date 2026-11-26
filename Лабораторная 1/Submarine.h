#ifndef SUBMARINE_H
#define SUBMARINE_H

#include "Ship.h"

class Submarine : public Ship {
private:
    double length_;
    double width_;
    int crew_;
    double underwaterTime_;
    double maxSpeed_;
    std::string armament_;

public:
    Submarine();

    Submarine(double length, double width,
        int crew, double underwaterTime,
        double maxSpeed, std::string armament);

    Submarine(const Submarine& other);
    ~Submarine() override;

    double getLength() const;
    double getWidth() const;
    int getCrew() const;
    double getUnderwaterTime() const;
    double getMaxSpeed() const;
    std::string getArmament() const;

    void setLength(double value);
    void setWidth(double value);
    void setCrew(int value);
    void setUnderwaterTime(double value);
    void setMaxSpeed(double value);
    void setArmament(std::string value);

    Submarine& operator=(const Submarine& other);

    void input() override;
    void print() const override;
    void save(std::ostream& out) const override;
    void load(std::istream& in) override;
    int getType() const override;
    Ship* clone() const override;
};

#endif
