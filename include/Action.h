#pragma once

#include "MemorySystem.h"
#include "FileManager.h"

class Action {
public:
    virtual bool ejecutar() = 0;
    virtual ~Action() = default;
};

class GreetingAction : public Action {
public:
    bool ejecutar() override;
};

class ExitAction : public Action {
public:
    bool ejecutar() override;
};

class MemoryAction : public Action {
private:
    MemorySystem& memoria;
    bool modoGuardar;

public:
    MemoryAction(MemorySystem& sistema, bool guardar);

    bool ejecutar() override;
};

class SearchAction : public Action {
private:
    const FileManager& gestor;

public:
    SearchAction(const FileManager& archivos);

    bool ejecutar() override;
};