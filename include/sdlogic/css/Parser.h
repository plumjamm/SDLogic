#ifndef SDLOGIC_PARSER_H
#define SDLOGIC_PARSER_H

#include <string>
#include <string_view>
#include <vector>

#include <sdlogic/css/Rule.h>

namespace sdlogic {

    enum class TokenType {Identifier, LBrace, RBrace, Colon, Semicolon, Hash, Dot};

    struct Token {
        TokenType type;
        std::string value; //对应的值
    };

    //输入一个css串 返回一个token序列
    std::vector<Token> setTokens(std::string_view css);

    //辅助parse的复制函数 其中pos为当前token容器内的指针
    //选择器读取
    [[nodiscard]] Selector readSelector(const std::vector<Token> &token, size_t &pos);
    //声明块读取
    [[nodiscard]] std::map<std::string, PropertyValue> readDeclaration(std::vector<Token> token, size_t &pos);
    //处理值
    PropertyValue setValue(ValueType type, Token token);

    // CSS 解析器
    class Parser {
        public:
            static std::vector<Rule> parse(std::string_view css);
    };

}

#endif //SDLOGIC_PARSER_H