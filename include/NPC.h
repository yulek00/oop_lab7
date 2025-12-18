#pragma once

#include <string>
#include <memory>
#include "position.h"

class Visitor;

enum class NpcType {
    Unknown,
    Elf,
    Dragon,
    Druid
};

std::string NpcTypeToString(NpcType type);
int moveDistance(NpcType type);
int attackDistance(NpcType type);

class NPC {
public:
    NPC(double x, double y, const std::string& name, const NpcType type);
    virtual ~NPC() = default;

    double GetX() const;
    double GetY() const;
    const std::string& Name() const;
    NpcType Type() const;
    void print() const;
    virtual void Accept(Visitor& visitor) = 0;
    virtual void moveRandomly() = 0;

protected:
    double x;
    double y;
    std::string name;
    NpcType type;
};

class Elf: public NPC {
public:
    Elf(double x, double y, const std::string& name);
    void Accept(Visitor& visitor) override;
    void moveRandomly() override;
};

class Dragon: public NPC {
public:
    Dragon(double x, double y, const std::string& name);
    void Accept(Visitor& visitor) override;
    void moveRandomly() override;
};

class Druid: public NPC {
public:
    Druid(double x, double y, const std::string& name);
    void Accept(Visitor& visitor) override;
    void moveRandomly() override;
};

std::string NpcTypeToString(NpcType type);
int moveDistance(NpcType type);
int attackDistance(NpcType type);