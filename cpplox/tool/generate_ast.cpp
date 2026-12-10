#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <format>
#include <string>

std::vector<std::string> split(std::string word, char delim, bool two_parts = false)
{
    std::vector<std::string> parts;
    std::istringstream in((std::string(word)));
    std::string item;

    while (std::getline(in, item, delim))
    {
        parts.push_back(item);
    }
    if (two_parts)
    {
        for (std::size_t i = 2; i < parts.size(); i++)
        {
            parts[1] += ":" + parts[i];
        }
    }

    return parts;
}

std::string trim(const std::string &s)
{
    const char *ws = " \t\n\r\f\v";
    auto start = s.find_first_not_of(ws);
    if (start == std::string::npos)
        return ""; // all whitespace (or empty)
    auto end = s.find_last_not_of(ws);
    return s.substr(start, end - start + 1);
}

void define_visitor(std::ofstream &writer_h, std::string basename, std::vector<std::string> types)
{
    writer_h << std::format("struct {}Visitor {{\n", basename);
    writer_h << std::format("\tvirtual ~{}Visitor() = default;\n", basename);
    for (auto type : types)
    {
        std::string class_name = trim(split(type, ':', true)[0]);
        writer_h << std::format("\tvirtual Object visit{0}{1}(const {0}& e) = 0;\n", class_name, basename);
    }
    writer_h << "};\n\n";
}

void display_field(std::ofstream &writer_h, std::string &field)
{
    field = trim(field);
    auto field_type_name = split(field, ' ');
    auto type = field_type_name[0];

    writer_h << std::format("std::unique_ptr<{}> ", type);
    writer_h << field_type_name[1];
}

void define_type(std::ofstream &writer_h, std::string basename, std::string classname, std::string field_list)
{
    writer_h << std::format("struct {} : {} {{\n", classname, basename);

    writer_h << std::format("\t{}(", classname);
    std::string delim = "";
    for (auto field : split(field_list, ','))
    {
        writer_h << delim;
        display_field(writer_h, field);
        delim = ", ";
    }

    writer_h << ") \n";
    writer_h << "\t\t: ";
    delim = "";
    for (auto field : split(field_list, ','))
    {
        writer_h << delim;
        field = trim(field);
        std::string field_name = split(field, ' ')[1];
        writer_h << std::format("{0}(std::move({0}))", field_name);
        delim = ", ";
    }
    writer_h << " {}\n\n";

    for (auto field : split(field_list, ','))
    {
        writer_h << "\t";
        display_field(writer_h, field);
        writer_h << ";\n";
    }
    writer_h << std::format("\tObject accept({0}Visitor& v) const override {{ return v.visit{1}{0}(*this); }}\n", basename, classname);

    writer_h << "};\n";
}

void define_ast(std::string output_dir, std::string basename, std::vector<std::string> types, std::vector<std::string> includes = {})
{
    std::string path_h = std::format("{}/{}.h", output_dir, basename);
    std::ofstream writer_h(path_h);

    writer_h << "#pragma once\n\n";
    writer_h << "#include \"token.h\"\n\n";

    for (auto file : includes)
    {
        writer_h << std::format("#include \"{}.h\"\n", file);
    }
    if (includes.size())
        writer_h << "\n";

    writer_h << "#include <memory>\n\n";
    writer_h << "#include <vector>\n\n";

    writer_h << "namespace ast {\n\n";

    for (auto type : types)
    {
        std::string class_name = trim(split(type, ':', true)[0]);
        writer_h << std::format("struct {};\n", class_name);
    }
    writer_h << "\n";

    define_visitor(writer_h, basename, types);

    writer_h << std::format("struct {} {{\n", basename);
    writer_h << std::format("\tvirtual ~{}() = default;\n", basename);
    writer_h << std::format("\tvirtual Object accept({}Visitor& v) const = 0;\n", basename);
    writer_h << "};\n\n";

    for (auto type : types)
    {
        std::string class_name = trim(split(type, ':', true)[0]);
        std::string field_list = trim(split(type, ':', true)[1]);
        define_type(writer_h, basename, class_name, field_list);
        writer_h << "\n";
    }

    writer_h << "}";
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        std::cerr << "Usage: ./generate_ast <output directory>\n";
        return 64;
    }
    std::string output_dir = argv[1];

    define_ast(output_dir, "Expr", {"Assign : Token name, Expr value", "Binary : Expr left, Token oper, Expr right", "Call : Expr callee, Token paren, std::vector<std::unique_ptr<ast::Expr>> arguments", "Grouping: Expr expression", "Literal: Object value", "Logical : Expr left, Token oper, Expr right", "Unary: Token oper, Expr right", "Variable : Token name"});
    define_ast(output_dir, "Stmt", {"Block : std::vector<std::unique_ptr<Stmt>> statements", "Expression : Expr expression", "Function : Token name, std::vector<Token> params, std::vector<std::unique_ptr<ast::Stmt>> body", "If : Expr condition, Stmt then_branch, Stmt else_branch", "Print : Expr expression", "Return : Token keyword, Expr value", "Var : Token name, Expr initializer", "While : Expr condition, Stmt body"}, {"Expr"});
}