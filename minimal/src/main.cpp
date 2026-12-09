#include <Geode/Geode.hpp>
#include <Geode/modify/EndLevelLayer.hpp>

using namespace geode::prelude;

class $modify(CoinEndscreenMod, EndLevelLayer) {
    void customSetup() {
        EndLevelLayer::customSetup();

        auto playLayer = PlayLayer::get();
        if (!playLayer || !playLayer->m_level) return;

        auto level = playLayer->m_level;
        auto mainLayer = this->getChildByID("main-layer");
        if (!mainLayer) return;

        // 1. Үлкен тақырыпты әрқашан "Like and Subscribe" етіп қою
        if (auto titleLabel = typeinfo_cast<CCLabelBMFont*>(mainLayer->getChildByID("level-complete-text"))) {
            titleLabel->setString("Like and Subscribe");
            titleLabel->limitLabelWidth(380.0f, 1.0f, 0.4f);
        }

        // 2. Тиындардың түсіне қарай астындағы ұсақ мәтінді таңдау
        bool hasBrownCoins = (level->m_coins > 0) && (!level->m_coinsVerified);
        std::string subText = hasBrownCoins 
            ? "Brown coin is unnecessary because it doesn't count" 
            : "Level Complete";

        // 3. Астындағы ұсақ мақтау сөзін (end-text) тауып, ауыстыру
        if (auto endTextLabel = typeinfo_cast<CCLabelBMFont*>(mainLayer->getChildByID("end-text"))) {
            endTextLabel->setString(subText.c_str());
            endTextLabel->limitLabelWidth(340.0f, 0.7f, 0.3f);
        } else if (auto textArea = typeinfo_cast<TextArea*>(mainLayer->getChildByID("end-text"))) {
            textArea->setString(subText.c_str());
        }
    }
};
