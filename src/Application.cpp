#include "Application.h"
#include "Audio.h"
#include "Engine.h"
#include "Font.h"
#include "GameUtil.h"
#include "INIReader.h"
#include "Random.h"
#include "TextureManager.h"
#include "TitleScene.h"
#include "UIKeyConfig.h"
#include "Save.h"
#include "KYS2MainScene.h"
#include "KYS2Event.h"
#include "KYS2TittleScene.h"

#include <fstream>

//这里初始化不知有没有问题
int KYS2Event::shaolin_cf = 0;

Application::Application()
{
}

Application::~Application()
{
}

int Application::run()
{
    
    auto engine = Engine::getInstance();
    engine->setStartWindowSize(600, 480);
    engine->init();    //引擎初始化之后才能创建纹理
    engine->createAssistTexture(400, 250);
    
    config();
    auto save = Save::getInstance();
    save->saveRToDB(0);
    save->loadRFromDB(0);
    Save::kys2_setLevelUpList();

    //在这里赋值好像不太合适，哈哈

    
    std::ofstream out1("base_info.txt");
    if (!out1.is_open())
    {
        std::cerr << "无法打开文件!" << std::endl;
        return 1;
    }

    std::vector<NewSave::FieldInfo> info = NewSave::getFieldInfo("Base");
    int sizes = info.size();
    for (int i = 0; i < sizes; i++)
    {
        std::string tmp = fmt1::format("name is {}, offset is {}"
            ,info[i].name, info[i].offset);
        out1 << tmp << std::endl;
    }

    std::ofstream out2("role_info.txt");
    if (!out1.is_open())
    {
        std::cerr << "无法打开文件!" << std::endl;
        return 1;
    }

    info = NewSave::getFieldInfo("kys2role");
    sizes = info.size();
    for (int i = 0; i < sizes; i++)
    {
        std::string tmp = fmt1::format("name is {}, offset is {}"
            , info[i].name, info[i].offset);
        out2 << tmp << std::endl;
    }
    

    //fmt1::print("info1 name is {},offset is{}",info[0].name,info[0].offset);

    /*
    fmt1::print("the SQ1 is {} the SQ2 is {} the jjj is {}.\n",save->SQ1,save->SQ2,std::string(save->jjj));
    fmt1::print("the magic1 is {}.\n", save->getMagic(1)->Name);
    fmt1::print("the rolename is {}.\n", save->getKYS2Role(0)->Name);
    fmt1::print("the neigongname is {}.\n", save->getKYS2Neigong(1)->Name);
    fmt1::print("the headsname is {}.\n", save->getKYS2Head(0)->Name1);
    fmt1::print("the shopsname is {}.\n", save->getKYS2Shop(0)->intro);
    fmt1::print("the itemname is {}.\n", save->getKYS2Item(0)->Name);
    fmt1::print("the submapbuttonname is {}.\n", save->getKYS2SubMapInfo(0)->getChildText(2));
    */

    //auto s = std::make_shared<KYS2MainScene>();    //开始界面
    //这就已经不是单例模式了
    //s->run();


    //std::string path = fmt1::format("fight/fight{:03}", 0);
    //TextureManager::getInstance()->getTexture(path,0);
    
    auto s = std::make_shared<KYS2TittleScene>();    //开始界面
    s->run();

    //强制进入医馆，事件57
    //KYS2MainScene::getInstance()->forceEnterSubScene(2,57);
    //KYS2MainScene::getInstance()->run();

    //writeFile();

    return 0;
}

void Application::writeFile()
{
    /*
    std::vector<short> indexData = {
        
    27,-3, 25,-3, 22,-4, 20,-5, 20,-5, 20,-5,
    22,-4, 25,-3,

    -169,-59, -165,-59, -166,-59, -159,-59,
    -165,-59, -230,-143, -211,-120,
    -192,-111, -154,-55,

    7,8, -4,12, 21,14, 11,12, 28,12, 39,11,
    40,10, 17,9, 9,7,
    9,7, 9,7, 9,7, 9,7,

    24,-1, 22,-1, 30,-11, 8,-12, -11,13, -18,13, -15,34
    };
    */

    /*
    std::vector<short> indexData = {

        10,-24, 10,-24, 10,-24, 21,-27,  23,-29,
        28,-37, 25,-37, 15,-59, 12,-106,
        -135,182, -210,-162, -285,-142,
        -361,-123
    };
    */

    std::vector<short> indexData = {

        -9,13,
        - 9,13,
        - 6,12,
        - 6,13,
        - 4,13,
        - 6,13,
        - 6,13,
        - 6,13,

        136,62,
        136,64,
        136,65,
        136,62,
        136,64,
        136,65,
        136,65,
        151,43,
        163,29,
        171,24,
        171,32,
        181,67,
        181,87,
        178,89,
        183,92,
        181,89,
        188,89,

        - 9,14,
        - 29,32,
        - 31,36,
        - 13,40,
        - 6,44
    };

    std::vector<short> indexData1(indexData.size());
    std::transform(indexData.begin(), indexData.end(),
        indexData1.begin(), [](int n) {return -n; });
    // 1. 将 vector<short> 转为 string（二进制形式）
    const char* byteData = reinterpret_cast<const char*>(indexData1.data());
    size_t byteSize = indexData1.size() * sizeof(short);
    std::string binaryStr(byteData, byteSize);

    // 2. 将 string 写入 .ka 文件（二进制模式）
    std::ofstream outFile("index.ka", std::ios::binary);
    if (outFile) {
        outFile.write(binaryStr.data(), binaryStr.size());
        outFile.close();
        std::cout << "文件写入成功！" << std::endl;
    }
    else {
        std::cerr << "无法打开文件！" << std::endl;
        return;
    }
}

void Application::config()
{
    auto game = GameUtil::getInstance();
    //RunNode::setRefreshInterval(game->getReal("game", "refresh_interval", 16));
    Audio::getInstance()->setVolume(game->getInt("music", "volume", 50));
    KYS2Event::getInstance()->setUseScript(game->getInt("game", "use_script", 0));
    Font::getInstance()->setStatMessage(game->getInt("game", "stat_font", 0));
    Font::getInstance()->setSimplified(game->getInt("game", "simplified chinese", 1));
    Engine::getInstance()->setWindowTitle(game->getString("game", "title", "All Heroes in Kam Yung Stories"));
    TextureManager::getInstance()->setLoadFromPath(game->getInt("game", "png_from_path", 0));
    TextureManager::getInstance()->setLoadAll(game->getInt("game", "load_all_png", 0));
    UIKeyConfig::readFromString(game->getString("game", "key", ""));

    Role::setMaxValue();
    Role::setLevelUpList();
    Item::setSpecialItems();

}
