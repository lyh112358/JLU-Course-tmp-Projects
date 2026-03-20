#include <iostream>
#include <vector>

enum Level
{
    INFO,
    WARNING,
    ERROR
};

class LogMsg
{
private:
    Level my_level;
    std::string key_words;

public:
    LogMsg(Level l, std::string kw) : my_level(l), key_words(kw)
    {
    }
    Level get_level()
    {
        return this->my_level;
    }
    std::string &get_key_words()
    {
        return this->key_words;
    }
};
class IlogFilter
{
public:
    virtual ~IlogFilter() = default;
    virtual bool filter(LogMsg msg) = 0;
};
class LevelFilter : public IlogFilter
{
private:
    Level lev_wanted;

public:
    LevelFilter(Level l) : lev_wanted(l) {}
    bool filter(LogMsg msg) override
    {
        if (msg.get_level() >= lev_wanted)
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }
    Level &get_lev_wanted()
    {
        return this->lev_wanted;
    }
};
class KeywordFilter : public IlogFilter
{
private:
    std::string keyword_wanted;

public:
    KeywordFilter(std::string str) : keyword_wanted(str) {}
    std::string get_keyword_wanted()
    {
        return this->keyword_wanted;
    }
    bool filter(LogMsg msg) override
    {
        if (msg.get_key_words().find(this->keyword_wanted) != std::string::npos)
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }
};
class IlogWriter
{
public:
    virtual ~IlogWriter() = default;
    virtual void write(LogMsg msg) = 0;
};
class consoleWriter : public IlogWriter
{
public:
    void write(LogMsg msg) override
    {
        std::cout << "Outputing to console..." << "\n"
                  << "KeyWord:" << msg.get_key_words() << "\n";
    }
};
class FileWriter : public IlogWriter
{
public:
    void write(LogMsg msg) override
    {
        std::cout << "Outputing to file..." << "\n"
                  << "KeyWord:" << msg.get_key_words() << "\n";
    }
};
class Logger
{
private:
    std::vector<IlogFilter *> my_logFilter;
    std::vector<IlogWriter *> my_logWriter;
    Logger() = default;
    Logger(const Logger &) = delete;
    Logger &operator=(const Logger &) = delete;

public:
    void add_logFilter(IlogFilter *a_logFilter)
    {
        this->my_logFilter.push_back(a_logFilter);
    }
    void add_logWriter(IlogWriter *a_logWriter)
    {
        this->my_logWriter.push_back(a_logWriter);
    }
    static Logger &get_my_logger()
    {
        static Logger my_logger;
        return my_logger;
    }
    void log(std::string message, Level level)
    {
        LogMsg my_msg(level, message);
        for (auto logf : my_logFilter)
        {
            if (logf->filter(my_msg) == 0)
            {
                return;
            }
        }
        for (auto logw : my_logWriter)
        {
            logw->write(my_msg);
        }
    }
};
class Encryptor
{
public:
    std::string encrypt(std::string str)
    {
        str.insert(0, "0");
        return str;
    }
};
class SecureNetworkWriter : public Encryptor, public IlogWriter
{
public:
    void write(LogMsg msg) override
    {
        std::string encrypted_str = encrypt(msg.get_key_words());
        std::cout << "Outputing to secure network..." << "\n"
                  << "KeyWord:" << encrypted_str << "\n";
    }
};

int main()
{
    // 1. 获取 Logger 单例
    Logger &logger = Logger::get_my_logger();

    std::cout << "=== System Init ===" << std::endl;

    // 2. 创建并添加过滤器 (Filters)
    // 过滤器A: 只放行 WARNING 及以上等级
    LevelFilter *lvlFilter = new LevelFilter(WARNING);
    logger.add_logFilter(lvlFilter);

    // 过滤器B: 必须包含关键字 "Error"
    // KeywordFilter* keyFilter = new KeywordFilter("Error");
    // logger.add_logFilter(keyFilter); // 暂时注释掉，先测等级

    // 3. 创建并添加写入器 (Writers)
    consoleWriter *conWriter = new consoleWriter();
    FileWriter *fileWriter = new FileWriter();
    SecureNetworkWriter *netWriter = new SecureNetworkWriter();

    logger.add_logWriter(conWriter);  // 输出到控制台
    logger.add_logWriter(fileWriter); // 输出到文件
    logger.add_logWriter(netWriter);  // 输出到加密网络

    // 4. 开始测试日志

    std::cout << "\n--- Test Case 1: INFO Log (Should be ignored) ---" << std::endl;
    // 因为 LevelFilter 设置为 WARNING，所以 INFO 应该没有任何输出
    logger.log("System normal check.", INFO);

    std::cout << "\n--- Test Case 2: WARNING Log (Should pass) ---" << std::endl;
    // 应该输出到所有 Writer
    logger.log("Disk space low!", WARNING);

    std::cout << "\n--- Test Case 3: ERROR Log (Should pass) ---" << std::endl;
    // 应该输出到所有 Writer，并且注意看 SecureNetworkWriter 的输出是否以 "0" 开头
    logger.log("Database connection failed!", ERROR);

    // 5. 清理内存 (模拟系统关闭)
    // 注意：实际工程中通常由 Logger 析构或使用智能指针，这里手动演示
    delete lvlFilter;
    // delete keyFilter;
    delete conWriter;
    delete fileWriter;
    delete netWriter;

    return 0;
}