#include <Geode/Geode.hpp>
#include <Geode/modify/CCScale9Sprite.hpp>
#include <Geode/modify/CCSprite.hpp>

using namespace geode::prelude;

// Барлық терезелер, панельдер және NPS меню фонын қап-қара қылып, ақ сызық қосу
class $modify(BWBox, cocos2d::extension::CCScale9Sprite) {
    bool initWithBatchNode(CCSpriteBatchNode* batchnode, CCRect rect, bool rotated, CCRect capInsets) {
        if (!CCScale9Sprite::initWithBatchNode(batchnode, rect, rotated, capInsets)) return false;

        this->setColor({0, 0, 0});
        this->setOpacity(255);
        this->scheduleOnce(schedule_selector(BWBox::addWhiteBorder), 0.f);
        return true;
    }

    void addWhiteBorder(float) {
        if (this->getChildByID("bw-border")) return;
        CCSize size = this->getContentSize();
        if (size.width <= 0 || size.height <= 0) return;

        auto border = CCDrawNode::create();
        border->setID("bw-border");
        CCPoint verts[4] = {
            {0.f, 0.f},
            {size.width, 0.f},
            {size.width, size.height},
            {0.f, size.height}
        };
        border->drawPolygon(verts, 4, {0.f, 0.f, 0.f, 0.f}, 1.2f, {1.f, 1.f, 1.f, 1.f});
        this->addChild(border, 99);
    }
};

// Негізгі артқы фондарды қап-қара қылу
class $modify(BWSprite, CCSprite) {
    bool initWithTexture(CCTexture2D* texture, const CCRect& rect, bool rotated) {
        if (!CCSprite::initWithTexture(texture, rect, rotated)) return false;
        this->scheduleOnce(schedule_selector(BWSprite::checkAndStyle), 0.f);
        return true;
    }

    void checkAndStyle(float) {
        CCSize size = this->getContentSize();
        if (size.width >= 400.f && size.height >= 300.f) {
            this->setColor({0, 0, 0});
        }
    }
};
