#include "Expr.h"
#include "Stmt.h"
#include "interpreter.h"

#include <vector>
#include <unordered_map>

enum class FunctionType {
    NONE,
    FUNCTION
};

class Resolver : ast::ExprVisitor, ast::StmtVisitor
{
public:
    Resolver(Interpreter &interpreter) : interpreter(interpreter) {}

    Object visitLiteralExpr(const ast::Literal&) override;
    Object visitGroupingExpr(const ast::Grouping &expr) override;
    Object visitUnaryExpr(const ast::Unary &expr) override;
    Object visitBinaryExpr(const ast::Binary &expr) override;

    Object visitVariableExpr(const ast::Variable &expr) override;
    Object visitAssignExpr(const ast::Assign &expr) override;

    Object visitLogicalExpr(const ast::Logical &expr) override;

    Object visitCallExpr(const ast::Call &expr) override;

    Object visitBlockStmt(const ast::Block &stmt) override;

    Object visitExpressionStmt(const ast::Expression &stmt) override;
    Object visitIfStmt(const ast::If &stmt) override;
    Object visitWhileStmt(const ast::While &stmt) override;
    Object visitPrintStmt(const ast::Print &stmt) override;

    Object visitVarStmt(const ast::Var &stmt) override;
    Object visitFunctionStmt(const ast::Function &stmt) override;
    Object visitReturnStmt(const ast::Return &stmt) override;

    void resolve(const std::vector<std::unique_ptr<ast::Stmt>> &stmts);

private:
    Interpreter &interpreter;
    std::vector<std::unordered_map<std::string, bool>> scopes;
    FunctionType current_function = FunctionType::NONE;

    void resolve(const ast::Stmt &stmt);
    void resolve(const ast::Expr &expr);

    void begin_scope();
    void end_scope();

    void declare(const Token &name);
    void define(const Token &name);

    template <class T>
    std::unique_ptr<T> map_access(const std::unordered_map<std::string, T> &umap, const std::string &key) const;

    void resolve_local(const ast::Expr &expr, const Token &name);
    void resolve_function(const ast::Function &function, FunctionType type);
};

template <class T>
inline std::unique_ptr<T> Resolver::map_access(const std::unordered_map<std::string, T> &umap, const std::string &key) const
{
    auto it = umap.find(key);
    if (it == umap.end())
        return nullptr;
    else
        return std::make_unique<T>(it->second);
}