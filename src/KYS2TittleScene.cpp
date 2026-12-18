#include "KYS2TittleScene.h"

#include <Timer.h>
#include <ctime>

#include "Console.h"
#include "GameUtil.h"
#include "Random.h"
#include "Save.h"
#include "SubScene.h"
#include "TextureManager.h"
#include "UI.h"
#include "UISave.h"
#include "filefunc.h"
#include "Engine.h"
//#include "KYS2MSButton.h"
#include "game_data.h"
#include "KYS2SubScene.h"
#include "KYS2Event.h"
#include "KYS2DrawNode.h"
#include "KYS2Button.h"
#include "KYS2IntrodScene.h"
#include "KYS2UISave.h"
#include "KYS2MainScene.h"
#include "KYS2RandomRoleScene.h"

KYS2TittleScene::KYS2TittleScene()
{
    full_window_ = 1;

    now_frame = 0;
    bg_start_frame = UI_TITLE_BG_START_FRAME;
    bg_final_frame = UI_TITLE_BG_FINAL_FRAME;

    bg_start_alpha = UI_TITLE_BG_START_ALPHA;
    bg_alpha = bg_start_alpha;
    bg_step_alpha = UI_TITLE_BG_STEP_ALPHA;

    title_start_frame = UI_TITLE_BT_START_FRAME;
    title_final_frame = UI_TITLE_BT_FINAL_FRAME;

    title_start_id = UI_TITLE_BT_START_ID;
    title_final_id = UI_TITLE_BT_FINAL_ID;

    title_now_id = title_start_id;
    title_x = UI_TITLE_BT_POS_X;
    title_y = UI_TITLE_BT_POS_Y;

    paper_start_frame = UI_TITLE_PAPER_START_FRAME;
    paper_final_frame= UI_TITLE_PAPER_FINAL_FRAME;
    paper_id = UI_TITLE_PAPER_ID;

    paper_rel_pos_x= UI_TITLE_PAPER_REL_POS_X;
    paper_start_pos_x=UI_TITLE_PAPER_START_POS_X;
    paper_start_pos_y= UI_TITLE_PAPER_START_POS_Y;
    paper_final_pos_x= UI_TITLE_PAPER_FINAL_POS_X;
    paper_final_pos_y= UI_TITLE_PAPER_FINAL_POS_Y;

    paper_now_pos_x = paper_start_pos_x;
    paper_now_pos_y = paper_start_pos_y;

    ts_total_frame= UI_TITLE_TOTAL_FRAME;

    delay = UI_TITLE_DELAY_FRAME;


    button_w = 46;
    button_h = 101;
    button1_x = UI_TITLE_BUTTON1_POS_X;
    button1_y= UI_TITLE_BUTTON1_POS_Y;
    button_step_x= UI_TITLE_BUTTON_STEP_POS_X;

    button1_normal_id = UI_TITLE_BUTTON1_ID;
    button1_pass_id = button1_normal_id+1;
    button1_press_id = button1_pass_id+1;

    button2_normal_id = UI_TITLE_BUTTON2_ID;
    button2_pass_id = button2_normal_id + 1;
    button2_press_id = button2_pass_id + 1;

    button3_normal_id = UI_TITLE_BUTTON3_ID;
    button3_pass_id = button3_normal_id + 1;
    button3_press_id = button3_pass_id + 1;

    button4_normal_id = UI_TITLE_BUTTON4_ID;
    button4_pass_id = button4_normal_id + 1;
    button4_press_id = button4_pass_id + 1;

    button_crjh = std::make_shared<KYS2Button>(button1_x, button1_y,0,0,
        button_w,button_h,"titlescene",
        button1_normal_id, button1_pass_id, button1_press_id);

    button_fyzq = std::make_shared<KYS2Button>(button1_x+button_step_x, 
        button1_y, 0, 0,
        button_w, button_h, "titlescene",
        button2_normal_id, button2_pass_id, button2_press_id);

    button_qyhc = std::make_shared<KYS2Button>(button1_x + 2*button_step_x,
        button1_y, 0, 0,
        button_w, button_h, "titlescene",
        button3_normal_id, button3_pass_id, button3_press_id);

    button_fjgy = std::make_shared<KYS2Button>(button1_x + 3 * button_step_x,
        button1_y, 0, 0,
        button_w, button_h, "titlescene",
        button4_normal_id, button4_pass_id, button4_press_id);

    addChild(button_crjh);
    addChild(button_fyzq);
    addChild(button_qyhc);
    addChild(button_fjgy);
    setAllChildVisible(false);
    
    paper_tex = TextureManager::getInstance()->getTexture("titlescene", paper_id);
    paper_tex->load();

}

KYS2TittleScene::~KYS2TittleScene()
{
}

void KYS2TittleScene::updateInfo()
{
    int tmp_frame;
    int total_frame;
    int total_x, step_x;

    if (now_frame >= ts_total_frame)
    {
        setAllChildVisible(true);
        return;
    }
    else
        now_frame++;

    if (now_frame >= bg_start_frame)
    {
        tmp_frame = (now_frame - bg_start_frame) / delay;
        bg_alpha = bg_start_alpha + tmp_frame * bg_step_alpha;
        bg_alpha = bg_alpha > 100 ? 100 : bg_alpha;
    }

    if (now_frame >= title_start_frame)
    {
        tmp_frame = (now_frame - title_start_frame) / delay;
        title_now_id = title_start_id + tmp_frame;
        title_now_id = title_now_id > title_final_id ? title_final_id : title_now_id;
    }

    if (now_frame >= paper_start_frame)
    {
        tmp_frame = (now_frame - paper_start_frame);
        total_frame = paper_final_frame - paper_start_frame;
        total_x = paper_start_pos_x - paper_final_pos_x;
        step_x = total_x / total_frame;

        paper_now_pos_x = paper_start_pos_x - step_x* tmp_frame;
        if (paper_now_pos_x < paper_final_pos_x)
            paper_now_pos_x = paper_final_pos_x;
        
    }
}

void KYS2TittleScene::reset()
{
    now_frame = 0;
    bg_alpha = bg_start_alpha;
    title_now_id = title_start_id;
    paper_now_pos_x = paper_start_pos_x;
    paper_now_pos_y = paper_start_pos_y;
    setAllChildVisible(false);
}

void KYS2TittleScene::dealEvent(BP_Event& e)
{
    int get_result;
    if (now_frame <= ts_total_frame)
        updateInfo();

    if (now_frame >= ts_total_frame)
    {
        if (e.type == BP_MOUSEBUTTONUP)
        {
            if (active_child_ >= 0)
            {
                if (getChild(active_child_)->state_ == NodePress)
                {
                    //点击封剑归隐
                    if (active_child_ == 3)
                    {
                        setExit(true);
                    }
                    //点击群英荟萃
                    else if (active_child_ == 2)
                    {
                        auto introd = std::make_shared<KYS2IntrodScene>();
                        introd->run();
                        reset();
                    }

                    else if (active_child_ == 1)
                    {
                        auto save_ui = std::make_shared<KYS2UISave>();
                        save_ui->setType(1);
                        get_result=save_ui->run();

                        if(get_result>0)
                            if (save_ui->ifFileExist(get_result))
                            {
                                Save::getInstance()->load(get_result-1);
                                int cjid = Save::getInstance()->cjID;
                                KYS2MainScene::getInstance()->forceEnterSubScene(cjid,-1);
                                KYS2MainScene::getInstance()->run();
                            }
                            else
                            {
                                auto randomrole = std::make_shared<KYS2RandomRoleScene>();
                                randomrole->run();
                                //强制進入医馆
                                KYS2MainScene::getInstance()->forceEnterSubScene(9,57);
                                KYS2MainScene::getInstance()->run();
                                
                            }

                    }
                    else if (active_child_ == 0)
                    {
                        auto randomrole = std::make_shared<KYS2RandomRoleScene>();
                        randomrole->run();
                        //强制進入医馆
                        KYS2MainScene::getInstance()->forceEnterSubScene(9, 57);
                        KYS2MainScene::getInstance()->run();
                    }
                }
            }
        }
    }
}

void KYS2TittleScene::draw()
{
    //画战斗地图位置
    int paper_src_w, paper_src_h=200;
    int true_alpha;
    BP_Rect src_rect, dst_rect;
    true_alpha = bg_alpha * 255 / 100;

    Engine::getInstance()->fillColor({ 0,0,0,255 }, 0, 0, 600, 480);

    if (now_frame >= bg_start_frame)
        TextureManager::getInstance()->renderTexture("titlescene",
            0,0,0,{255,255,255,255},true_alpha);

    if (now_frame >= title_start_frame)
        TextureManager::getInstance()->renderTexture("titlescene",
            title_now_id, title_x, title_y,
            { 255,255,255,255 });

    if (now_frame >= paper_start_frame)
    {
        paper_src_w = paper_rel_pos_x - paper_now_pos_x;
        paper_src_w = paper_src_w > 274 ? 274 : paper_src_w;
        src_rect = { 0,0,paper_src_w,paper_src_h };
        dst_rect = { paper_now_pos_x,paper_now_pos_y,
            paper_src_w,paper_src_h };

        //Engine::getInstance()->renderCopy(paper_tex->tex[0], 
            //&src_rect, &dst_rect);

        //TextureManager::getInstance()->renderTexture("titlescene",
            //2, paper_now_pos_x, paper_now_pos_y,
            //{ 255,255,255,255 });


        //TextureManager::getInstance()->renderTexture(paper_tex,
            //paper_now_pos_x, paper_now_pos_y,
            //{ 255,255,255,255 });

        //必须要设置color才行
        Engine::getInstance()->setColor(paper_tex->tex[0], {255,255,255,255});
        Engine::getInstance()->renderCopy(paper_tex->tex[0], 
            &src_rect, &dst_rect);
    }
}


void KYS2TittleScene::onEntrance()
{
    reset();
}

void KYS2TittleScene::onExit()
{
}

void KYS2TittleScene::onPressedCancel()
{
}
