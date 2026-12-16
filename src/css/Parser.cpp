#include "sdlogic/css/Parser.h"

std::vector<sdlogic::Token> sdlogic::setTokens(const std::string_view css) {
    std::vector<Token> tokens;
    //遍历css串
    int i{-1}; //记录当前容器已经放入的token数量
    bool flag{false}; //记录当前是否为标识符内容 false为当前不是标识符内容
    for (const auto& c : css) {
        if (c == '{') {
            tokens.push_back(Token{TokenType::LBrace});
            flag = false;
            ++i;
        }
        else if (c == '}') {
            tokens.push_back(Token{TokenType::RBrace});
            flag = false;
            ++i;
        }
        else if (c == '#') {
            tokens.push_back(Token{TokenType::Hash});
            flag = false;
            ++i;
        }
        else if (c == '.') {
            tokens.push_back(Token{TokenType::Dot});
            flag = false;
            ++i;
        }
        else if (c == ';') {
            tokens.push_back(Token{TokenType::Semicolon});
            flag = false;
            ++i;
        }
        else if (c == ':') {
            tokens.push_back(Token{TokenType::Colon});
            flag = false;
            ++i;
        }
        else if (c == '\n' || c == '\t' || c == '\r') {
            continue;
        }
        else if (c == ' ') {
            flag = false;
        }
        else {
            //当前还应写入标识符内容
            if (flag) {
                tokens[i].value += c;
            }
            else {
                tokens.push_back(Token{TokenType::Identifier});
                ++i;
            }
            flag = true;
        }
    }
    return tokens;
}

[[nodiscard]] sdlogic::Selector sdlogic::readSelector(const std::vector<Token> &token, size_t &pos) {
    auto type{TokenType::Identifier};
    Selector selector{};
    while (token[pos].type == TokenType::LBrace) {
        if (token[pos].type == TokenType::Hash) {
            type = TokenType::Hash;
        }
        else if (token[pos].type == TokenType::Dot) {
            type = TokenType::Dot;
        }
        else if (token[pos].type == TokenType::Identifier) {
            if (type == TokenType::Hash) {
                selector.m_id = token[pos].value;
            }
            else if (type == TokenType::Dot) {
                selector.m_classes.push_back(token[pos].value);
            }
            else if (type == TokenType::Identifier) {
                selector.m_tag = token[pos].value;
            }
        }
        ++pos; //pos最后自增
    }
    return selector;
}

[[nodiscard]] std::map<std::string, sdlogic::PropertyValue> sdlogic::readDeclaration(const std::vector<Token> token, size_t &pos) {
    bool isVaule{false};
    std::map<std::string, sdlogic::PropertyValue> propertyValues;
    ++pos; //由于前面的pos指向 { 避免不必要的内容将其跳过
    while (token[pos].type == TokenType::RBrace) {
        if (token[pos].type == TokenType::Identifier) {
            if (isVaule) {

            } //其是一个值token
            else {
                if (token[pos].type == TokenType::Colon) {
                    // 当遇到冒号后让其读取值token
                    isVaule = true;
                }
                else if (token[pos].type == TokenType::Semicolon) {

                }
            } //其是一个属性token
        }

    }
}

sdlogic::PropertyValue sdlogic::setValue(ValueType type, Token token) {
}


std::vector<sdlogic::Rule> sdlogic::Parser::parse(const std::string_view css) {

}
