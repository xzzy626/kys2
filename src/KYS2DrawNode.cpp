#include "KYS2DrawNode.h"
#include "Font.h"
#include "Engine.h"

void KYS2DrawNode::addPicInfo(int num, int x, int y)
{
    Info info_tmp = {1,x,y,"",num,255};
    Infos.push_back(info_tmp);
}

void KYS2DrawNode::addPicInfotype2(const std::string& s, int num, int x, 
    int y,int alpha)
{
    int true_alpha = alpha * 255 / 100;
    Info info_tmp = { 2,x,y,s,num,255,0,true_alpha };
    Infos.push_back(info_tmp);
}

void KYS2DrawNode::picInfoAnimation(int num, int start_frame, int total_frame)
{
    int delay = 4;
    for (int i = 0; i < total_frame; i++)
    {
        auto animation= [&](void*) -> void
            {
                Infos[num].num = start_frame + i;
            };

        drawAndPresent(delay, animation);
    }
}

void KYS2DrawNode::picDeadAnimation(int num, int total_frame)
{
    int delay = 3;
    for (int i = 0; i < total_frame; i++)
    {
        auto animation = [&](void*) -> void
        {
                if (i < total_frame - 1)
                {
                    if (i % 2 == 0)
                    {
                        Infos[num].need_white=1;
                        Infos[num].alpha = 255;
                    }
                    else
                    {
                        Infos[num].need_white = 0;
                        //rgb三个通道分别进行调制，变为原来的3/4
                        Infos[num].alpha = 255 * 3 / 4;
                    }
                }
                else
                {
                    //删除掉这个元素，代表死亡
                    //Infos.erase(Infos.begin()+num);
                }
        };

        drawAndPresent(delay, animation);
    }

    Infos.erase(Infos.begin() + num);
    int num_info = Infos.size();
    for (int i = 0; i < num_info; i++)
    {
        Infos[i].need_white = 0;
        Infos[i].alpha = 255;
    }
}

void KYS2DrawNode::delNumPic(int num)
{
    Infos.erase(Infos.begin() + num);
}

void KYS2DrawNode::setNumPicPosition(int num, int x, int y)
{
    Infos[num].x = x;
    Infos[num].y = y;
}

//死掉多个人
void KYS2DrawNode::manyPicDeadAnimation(const std::vector<int>& pic_nums, 
    int total_frame)
{
    int delay = 3;
    int num_pic = pic_nums.size();

    for (int i = 0; i < total_frame; i++)
    {
        auto animation = [&](void*) -> void
            {
                if (i < total_frame - 1)
                {
                    if (i % 2 == 0)
                    {
                        for (int j = 0; j < num_pic; j++)
                        {
                            Infos[j].need_white = 1;
                            Infos[j].alpha = 255;
                        }
                    }
                    else
                    {
                        for (int j = 0; j < num_pic; j++)
                        {
                            Infos[j].need_white = 0;
                            //颜色变暗
                            Infos[j].alpha = 255*3/4;
                        }
                    }
                }
                else
                {
                    //删除掉这个元素，代表死亡
                    //Infos.erase(Infos.begin()+num);
                }
            };

        drawAndPresent(delay, animation);
    }

    for (int j = 0; j < num_pic; j++)
    {
        Infos.erase(Infos.begin() + pic_nums[j]-j);
    }


    int num_info = Infos.size();
    for (int i = 0; i < num_info; i++)
    {
        Infos[i].need_white = 0;
        Infos[i].alpha = 255;
    }
}


//此为移动动画的显示，并且可以设置每一帧的ID
void KYS2DrawNode::setSomePicPositionAndID(const std::vector<int>& pic_num,
    const std::vector<int>& pic_id, const std::vector<int>& pic_x,
    const std::vector<int>& pic_y,int delay_,int if_del)
{
    int total_count = pic_id.size();
    int num_pic = pic_num.size();
    int total_frame = total_count / num_pic;
    int delay = delay_;

    for (int i = 0; i < total_frame; i++)
    {
        auto animation = [&](void*) -> void
            {
                for (int j = 0; j < num_pic; j++)
                {
                    Infos[pic_num[j]].num = pic_id[num_pic*i+j];
                    Infos[pic_num[j]].x = pic_x[num_pic * i + j];
                    Infos[pic_num[j]].y = pic_y[num_pic * i + j];
                }
            };

        drawAndPresent(delay, animation);
    }

    if(if_del)
        for (int i = 0; i < num_pic; i++)
        {
            delNumPic(pic_num[i] - i);
        }
    drawAndPresent(1);
}


void KYS2DrawNode::setSomePicPositionAndAlpha(const std::vector<int>& pic_num,
    const std::vector<int>& pic_alpha, const std::vector<int>& pic_x,
    const std::vector<int>& pic_y, int delay_, int if_del)
{
    int total_count = pic_alpha.size();
    int num_pic = pic_num.size();
    int total_frame = total_count / num_pic;
    int delay = delay_;

    for (int i = 0; i < total_frame; i++)
    {
        auto animation = [&](void*) -> void
            {
                for (int j = 0; j < num_pic; j++)
                {
                    Infos[pic_num[j]].alpha1 = 
                        pic_alpha[num_pic * i + j]*255/100;
                    Infos[pic_num[j]].x = pic_x[num_pic * i + j];
                    Infos[pic_num[j]].y = pic_y[num_pic * i + j];
                }
            };

        drawAndPresent(delay, animation);
    }

    if (if_del)
    {
        for (int i = 0; i < num_pic; i++)
        {
            delNumPic(pic_num[i] - i);
        }
    }
    drawAndPresent(1);
}

void KYS2DrawNode::draw()
{
    for (auto& i : Infos)
    {
        if (i.type == 0)
        {
            if(i.text_w==0)
                Font::getInstance()->draw(i.text, 20, i.x, i.y /*BP_Color(e5)*/);
            else
                Font::getInstance()->drawReLine(i.text, i.font_size, i.x, i.y,
                    i.text_w,i.text_h,i.color);
        }
        else if (i.type == 1)
        {
            BP_Color color = { i.alpha,i.alpha,i.alpha,255};
            if(i.path.empty())
                TextureManager::getInstance()->renderTexture("event", i.num, i.x, i.y,
                    color, i.alpha1);
            else
                TextureManager::getInstance()->renderTexture(i.path, i.num, i.x, i.y,
                    color, i.alpha1);

            if (i.need_white)
            {
                auto tex = TextureManager::getInstance()->getTexture("event", i.num);
                if (tex)
                    tex->load();
                Engine::getInstance()->fillColor({255,255,255,125}, i.x, i.y, 
                    tex->w,tex->h);
            }
            
        }

        else if (i.type == 2)
        {
            BP_Color color = { 255,255,255,255 };
            TextureManager::getInstance()->renderTexture("event", i.num, i.x, i.y,
                color, i.alpha1);
            
            Font::getInstance()->draw(i.text, 20, i.x+10, i.y+10,
                {0,0,0,255},i.alpha1/*BP_Color(e5)*/);

        }
    }
}
