/*
 * Copyright (c) 2026 ThorVG project contributors. All rights reserved.
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */

#include "Example.h"

/************************************************************************/
/* ThorVG Drawing Contents                                              */
/************************************************************************/

struct UserExample : tvgexam::Example
{
    static constexpr uint32_t HatchCount = 15;
    static constexpr uint32_t BlinkInterval = 3000;
    static constexpr uint32_t BlinkDuration = 140;
    static constexpr float LinkDistance = 110.0f;

    tvg::Shape* background = nullptr;
    tvg::Shape* eggShell = nullptr;
    tvg::Shape* crackPath = nullptr;
    tvg::Shape* flash = nullptr;
    tvg::Shape* leftEye = nullptr;
    tvg::Shape* rightEye = nullptr;
    tvg::Shape* leftClosedEye = nullptr;
    tvg::Shape* rightClosedEye = nullptr;

    tvg::Scene* egg = nullptr;
    tvg::Scene* creature = nullptr;

    uint32_t clickCount = 0;
    uint32_t hatchStart = 0;

    float lastX = 0.0f;
    float lastY = 0.0f;

    bool eyesClosed = false;

    static float smooth(float value)
    {
        if (value < 0.0f) value = 0.0f;
        if (value > 1.0f) value = 1.0f;
        return value * value * (3.0f - 2.0f * value);
    }

    static tvg::Shape* createEgg()
    {
        auto shape = tvg::Shape::gen();

        shape->moveTo(400.0f, 110.0f);
        shape->cubicTo(295.0f, 112.0f, 220.0f, 235.0f, 205.0f, 385.0f);
        shape->cubicTo(187.0f, 555.0f, 270.0f, 690.0f, 400.0f, 710.0f);
        shape->cubicTo(530.0f, 690.0f, 613.0f, 555.0f, 595.0f, 385.0f);
        shape->cubicTo(580.0f, 235.0f, 505.0f, 112.0f, 400.0f, 110.0f);
        shape->close();

        return shape;
    }


    static void addTriangle(tvg::Scene* scene,
                            float x1, float y1,
                            float x2, float y2,
                            float x3, float y3,
                            uint8_t r, uint8_t g, uint8_t b)
    {
        auto shape = tvg::Shape::gen();
        shape->moveTo(x1, y1);
        shape->lineTo(x2, y2);
        shape->lineTo(x3, y3);
        shape->close();
        shape->fill(r, g, b);
        scene->add(shape);
    }

    void buildEgg(tvg::Canvas* canvas)
    {
        egg = tvg::Scene::gen();

        eggShell = createEgg();
        eggShell->fill(247, 247, 238);
        egg->add(eggShell);

        auto leftMark = tvg::Shape::gen();
        leftMark->appendCircle(285.0f, 335.0f, 65.0f, 55.0f);
        leftMark->fill(190, 231, 148);
        egg->add(leftMark);

        auto rightMark = tvg::Shape::gen();
        rightMark->appendCircle(515.0f, 405.0f, 55.0f, 85.0f);
        rightMark->fill(179, 220, 140);
        egg->add(rightMark);

        crackPath = tvg::Shape::gen();
        crackPath->strokeWidth(5.0f);
        crackPath->strokeFill(78, 70, 77);
        crackPath->strokeCap(tvg::StrokeCap::Round);

        auto clip = createEgg();
        clip->fill(255, 255, 255);
        crackPath->clip(clip);

        egg->add(crackPath);
        canvas->add(egg);
    }

    void buildCreature(tvg::Canvas* canvas)
    {
        creature = tvg::Scene::gen();
        creature->opacity(0);

        auto body = tvg::Shape::gen();
        body->moveTo(285.0f, 335.0f);
        body->lineTo(345.0f, 280.0f);
        body->lineTo(400.0f, 295.0f);
        body->lineTo(455.0f, 280.0f);
        body->lineTo(515.0f, 335.0f);
        body->lineTo(555.0f, 610.0f);
        body->lineTo(465.0f, 665.0f);
        body->lineTo(335.0f, 665.0f);
        body->lineTo(245.0f, 610.0f);
        body->close();
        body->fill(173, 91, 158);
        creature->add(body);

        addTriangle(creature, 285, 355, 145, 470, 265, 555, 158, 75, 146);
        addTriangle(creature, 515, 355, 655, 470, 535, 555, 157, 73, 145);

        addTriangle(creature, 285, 335, 400, 295, 335, 665, 194, 113, 178);
        addTriangle(creature, 400, 295, 515, 335, 465, 665, 164, 77, 151);
        addTriangle(creature, 400, 295, 465, 665, 335, 665, 185, 99, 169);

        leftEye = tvg::Shape::gen();
        leftEye->appendCircle(350.0f, 405.0f, 10.0f, 10.0f);
        leftEye->fill(20, 15, 24);
        creature->add(leftEye);

        rightEye = tvg::Shape::gen();
        rightEye->appendCircle(450.0f, 405.0f, 10.0f, 10.0f);
        rightEye->fill(20, 15, 24);
        creature->add(rightEye);

        leftClosedEye = tvg::Shape::gen();
        leftClosedEye->moveTo(339.0f, 405.0f);
        leftClosedEye->lineTo(361.0f, 405.0f);
        leftClosedEye->strokeWidth(5.0f);
        leftClosedEye->strokeFill(20, 15, 24);
        leftClosedEye->opacity(0);
        creature->add(leftClosedEye);

        rightClosedEye = tvg::Shape::gen();
        rightClosedEye->moveTo(439.0f, 405.0f);
        rightClosedEye->lineTo(461.0f, 405.0f);
        rightClosedEye->strokeWidth(5.0f);
        rightClosedEye->strokeFill(20, 15, 24);
        rightClosedEye->opacity(0);
        creature->add(rightClosedEye);

        auto mouth = tvg::Shape::gen();
        mouth->moveTo(335.0f, 455.0f);
        mouth->lineTo(465.0f, 455.0f);
        mouth->strokeWidth(5.0f);
        mouth->strokeFill(74, 42, 75);
        mouth->strokeCap(tvg::StrokeCap::Round);
        creature->add(mouth);

        canvas->add(creature);
    }

    void addCrack(float x, float y)
    {
        if (clickCount > 0) {
            auto dx = x - lastX;
            auto dy = y - lastY;
            auto distanceSquared = dx * dx + dy * dy;

            if (distanceSquared < LinkDistance * LinkDistance) {
                crackPath->moveTo(lastX, lastY);
                crackPath->lineTo(x, y);

                lastX = x;
                lastY = y;
                return;
            }
        }

        crackPath->moveTo(x, y);
        crackPath->lineTo(x - 22.0f, y - 27.0f);

        crackPath->moveTo(x, y);
        crackPath->lineTo(x + 28.0f, y - 12.0f);

        crackPath->moveTo(x, y);
        crackPath->lineTo(x + 7.0f, y + 31.0f);

        lastX = x;
        lastY = y;
    }

    void setEyesClosed(bool closed)
    {
        eyesClosed = closed;

        leftEye->opacity(closed ? 0 : 255);
        rightEye->opacity(closed ? 0 : 255);
        leftClosedEye->opacity(closed ? 255 : 0);
        rightClosedEye->opacity(closed ? 255 : 0);
    }

    bool content(tvg::Canvas* canvas, uint32_t w, uint32_t h) override
    {
        background = tvg::Shape::gen();
        background->appendRect(0, 0, w, h);
        background->fill(27, 32, 41);
        canvas->add(background);

        buildEgg(canvas);
        buildCreature(canvas);

        flash = tvg::Shape::gen();
        flash->appendRect(0, 0, w, h);
        flash->fill(255, 255, 255);
        flash->opacity(0);
        canvas->add(flash);

        return true;
    }

    bool clickdown(tvg::Canvas* canvas, int32_t x, int32_t y) override
    {
        if (clickCount >= HatchCount) return false;
        if (!eggShell->intersects(x, y, 1, 1, true)) return false;

        addCrack(float(x), float(y));
        ++clickCount;

        if (clickCount == HatchCount) {
            hatchStart = elapsed;
        }

        canvas->update();
        return true;
    }

    bool update(tvg::Canvas* canvas, uint32_t elapsed) override
    {
        if (clickCount < HatchCount) return false;

        auto progress = float(elapsed - hatchStart) / 1800.0f;
        
        if (progress < 0.5f) {
            auto value = smooth(progress * 2.0f);
            
            egg->opacity(static_cast<uint8_t>((1.0f - value) * 255.0f));
            flash->opacity(static_cast<uint8_t>(value * 255.0f));
            
        } else {
            auto value = smooth((progress - 0.5f) * 2.0f);

            background->fill(242, 232, 248);
            egg->opacity(0);

            flash->opacity(static_cast<uint8_t>((1.0f - value) * 255.0f));
            creature->opacity(static_cast<uint8_t>(value * 255.0f));
        }

        if (progress >= 1.0f) {
            egg->opacity(0);
            flash->opacity(0);
            creature->opacity(255);

            auto blinkTime = (elapsed - hatchStart - 1800u) % BlinkInterval;
            auto shouldClose = blinkTime < BlinkDuration;

            if (shouldClose != eyesClosed) {
                setEyesClosed(shouldClose);
                canvas->update();
                return true;
            }

            return false;
        }

        canvas->update();
        return true;
    }
};

/************************************************************************/
/* Entry Point                                                          */
/************************************************************************/

int main(int argc, char **argv)
{
    return tvgexam::main(new UserExample, argc, argv, true, 800, 800);
}
