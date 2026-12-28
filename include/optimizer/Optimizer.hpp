
#ifndef TENSORFORGE_OPTIMIZER_HPP
#define TENSORFORGE_OPTIMIZER_HPP

#include "ir/IR.hpp"
#include <string>
#include <vector>

using namespace std;

namespace tensorforge {

class OptimizationPass {
public:
    virtual ~OptimizationPass() = default;

    virtual void run(IRProgram& program) = 0;

    virtual string getName() const = 0;
};

class ConstantFoldingPass : public OptimizationPass {
public:
    void run(IRProgram& program) override;

    string getName() const override;
};

class ConstantPropagationPass : public OptimizationPass {
public:
    void run(IRProgram& program) override;

    string getName() const override;
};

class CommonSubexpressionEliminationPass : public OptimizationPass {
public:
    void run(IRProgram& program) override;

    string getName() const override;
};

class DeadCodeEliminationPass : public OptimizationPass {
public:
    void run(IRProgram& program) override;

    string getName() const override;
};

class LoopFusionPass : public OptimizationPass {
public:
    void run(IRProgram& program) override;

    string getName() const override;
};

class Optimizer {
private:
    vector<OptimizationPass*> passes;

public:
    void addPass(OptimizationPass* pass);

    void optimize(IRProgram& program);

    void clearPasses();

    vector<string> getPassNames() const;
};

}

#endif
