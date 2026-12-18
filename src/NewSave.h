#pragma once
#include "PotConv.h"
#include "Save.h"
#include "strfunc.h"
#include "fmt1.h"
#include <algorithm>

class NewSave
{
public:
    struct FieldInfo
    {
        std::string name;
        int type;    //0-int, 1-char 2-float
        int offset;
        size_t length;
        int col = -1;
        FieldInfo() {}
        FieldInfo(const std::string& n, int t, int o, size_t l, int c = -1) : name(n), type(t), offset(o), length(l), col(c) {}
    };
private:
    std::vector<FieldInfo> base_, item_list_, role_, item_, submapinfo_, magic_, shop_;
    std::vector<FieldInfo> kys2_role_;
    std::vector<FieldInfo> kys2_neigong_;
    std::vector<FieldInfo> kys2_head_;
    std::vector<FieldInfo> kys2_shop_;
    std::vector<FieldInfo> kys2_item_;
    std::vector<FieldInfo> kys2_submapinfo_;

    static NewSave* getInstance()
    {
        static NewSave ns;
        return &ns;
    }
public:
    NewSave() { initDBFieldInfo(); }

    static const std::vector<FieldInfo>& getFieldInfo(const std::string& name);    //这些索引其他地方可能用到

    void initDBFieldInfo();
    static void SaveDBBaseInfo(sqlite3* db, Save::BaseInfo* data, int length);
    static void LoadDBBaseInfo(sqlite3* db, Save::BaseInfo* data, int length);
    // 背包
    static void SaveDBItemList(sqlite3* db, ItemList* data, int length);
    static void LoadDBItemList(sqlite3* db, ItemList* data, int length);
    // 人物
    static void SaveDBRoleSave(sqlite3* db, const std::vector<Role>& data);
    static void LoadDBRoleSave(sqlite3* db, std::vector<Role>& data);
    // 物品
    static void SaveDBItemSave(sqlite3* db, const std::vector<Item>& data);
    static void LoadDBItemSave(sqlite3* db, std::vector<Item>& data);
    // 场景
    static void SaveDBSubMapInfoSave(sqlite3* db, const std::vector<SubMapInfo>& data);
    static void LoadDBSubMapInfoSave(sqlite3* db, std::vector<SubMapInfo>& data);
    // 武功
    static void SaveDBMagicSave(sqlite3* db, const std::vector<Magic>& data);
    static void LoadDBMagicSave(sqlite3* db, std::vector<Magic>& data);
    // 商店
    static void SaveDBShopSave(sqlite3* db, const std::vector<Shop>& data);
    static void LoadDBShopSave(sqlite3* db, std::vector<Shop>& data);

    //金庸人物
    static void SaveDBKYS2RoleSave(sqlite3* db, const std::vector<KYS2_Role>& data);
    static void LoadDBKYS2RoleSave(sqlite3* db, std::vector<KYS2_Role>& data);

    static void SaveDBKYS2NeigongSave(sqlite3* db, const std::vector<KYS2_Neigong>& data);
    static void LoadDBKYS2NeigongSave(sqlite3* db, std::vector<KYS2_Neigong>& data);

    static void SaveDBKYS2HeadSave(sqlite3* db, const std::vector<KYS2_Head>& data);
    static void LoadDBKYS2HeadSave(sqlite3* db, std::vector<KYS2_Head>& data);

    static void SaveDBKYS2ShopSave(sqlite3* db, const std::vector<KYS2_Shop>& data);
    static void LoadDBKYS2ShopSave(sqlite3* db, std::vector<KYS2_Shop>& data);

    static void SaveDBKYS2ItemSave(sqlite3* db, const std::vector<KYS2_Item>& data);
    static void LoadDBKYS2ItemSave(sqlite3* db, std::vector<KYS2_Item>& data);

    static void SaveDBKYS2SubMapInfoSave(sqlite3* db, const std::vector<KYS2_SubMapInfo>& data);
    static void LoadDBKYS2SubMapInfoSave(sqlite3* db, std::vector<KYS2_SubMapInfo>& data);

public:
    static int runSql(sqlite3* db, const std::string& cmd);

private:
    template <class T>
    static void writeValues(sqlite3* db, const std::string& table_name, std::vector<FieldInfo>& infos, const std::vector<T>& data)
    {
		int aa=0;
		sqlite3_exec(db, ("drop table " + table_name).c_str(), nullptr, nullptr, nullptr);
        std::string cmd = "create table " + table_name + "(";
        for (auto& info : infos)
        {
            cmd += info.name + " ";
            if (info.type == 0)
            {
                cmd += "int,";
            }
            else if (info.type == 1)
            {
                cmd += "text,";
            }
        }
        cmd.pop_back();
        cmd += ")";
		//fmt1::print("save cmd1 is {}.\n",cmd);
        sqlite3_exec(db, cmd.c_str(), nullptr, nullptr, nullptr);

        for (auto& data1 : data)
        {
            std::string cmd = "insert into " + table_name + " values(";
            for (auto& info : infos)
            {
                if (info.type == 0)
                {
                    cmd += std::to_string(*(int*)((char*)&data1 + info.offset)) + ",";
                }
                else
                {
                    cmd += "'" + std::string((char*)((char*)&data1 + info.offset)) + "',";
                }
            }
            cmd.pop_back();
            cmd += ")";
			
			//if(aa==0)
			//{
				//fmt1::print("save cmd2 is {}.\n",cmd);
				//aa=1;
			//}
			
            sqlite3_exec(db, cmd.c_str(), nullptr, nullptr, nullptr);
        }
		
    }

    template <class T>
    static void readValues(sqlite3* db, const std::string& table_name, std::vector<FieldInfo>& infos, std::vector<T>& data)
    {
        sqlite3_stmt* statement;
        std::string cmd = "select * from " + table_name;
        int r = sqlite3_prepare(db, cmd.c_str(), cmd.size(), &statement, nullptr);
        if (r)
        {
            fmt1::print("{}\n", sqlite3_errmsg(db));
        }

        for (int i = 0; i < sqlite3_column_count(statement); i++)
        {
            auto name = sqlite3_column_name(statement, i);
            for (auto& info : infos)
            {
                if (name == info.name)
                {
                    info.col = i;
                    break;
                }
            }
        }
        //读取
        int count = 0;
        while (sqlite3_step(statement) == SQLITE_ROW)
        {
            if (count + 1 >= data.size())
            {
				//break;
				data.emplace_back();
            }
            T& data1 = data[count];
            for (int i = 0; i < infos.size(); i++)
            {
                auto& info = infos[i];
                if (info.col >= 0)
                {
                    if (info.type == 0)
                    {
                        auto p = (int*)((char*)&data1 + info.offset);
                        *p = sqlite3_column_int(statement, info.col);
                    }
                    else
                    {
                        auto p = (char*)((char*)&data1 + info.offset);
                        std::string str((char*)sqlite3_column_text(statement, info.col));
                        //str = PotConv::utf8tocp936(str);
                        memset(p, 0, info.length);
                        //memcpy(p, str.data(), std::min(info.length, str.length()));
                        int min_length;
                        if (info.length < str.length())
                        {
                            min_length = info.length;
                        }
                        else
                        {
                            min_length = str.length();
                        }
                        //min_length = std::min(info.length, str.length());
                        memcpy(p, str.data(), min_length);
                    }
                }
            }
            count++;
        }
        sqlite3_finalize(statement);
    }
};
