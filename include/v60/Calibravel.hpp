#ifndef V60_CALIBRAVEL_HPP
#define V60_CALIBRAVEL_HPP

class Calibravel {
public:
    virtual ~Calibravel() = default;
    virtual void ajustarCliques(int novosCliques) = 0;
    virtual int lerCliques() const = 0;
};

#endif
