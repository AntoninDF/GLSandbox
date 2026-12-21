#include "Controller.h"
#include "../framework/Inputs.h"
#include "../framework/Application.h"


void Controller::update()
{
    printf("Updating controller");
    processInputs();
    updateSpeedMultiplier();
    isDirty = false;
}

void Controller::processInputs()
{
    const int movementInputs[] = { PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT, CHAR_UP, CHAR_DOWN, CHAR_LEFT, CHAR_RIGHT, CHAR_BOTTOM, CHAR_TOP, LSHIFT, SPACE };
    isDirty = isDirty || Inputs::anyPressed(&movementInputs);

    if (isDirty)
    {
        velocity  = vec3(0.f);
        angularVelocity = vec3(0.f);
        tweenSpeedMultiplier = glm::max(0.5f, tweenSpeedMultiplier);
    }

    if (enableRotation_keyPad)
    {
        float rs = rotationSpeed * tweenSpeedMultiplier * Application::getDeltaTime();
        if (Inputs::isPressed(PAD_UP))
            transform.addRotation(vec3(-rs, 0., 0.));
        if (Inputs::isPressed(PAD_DOWN))
            transform.addRotation(vec3(rs, 0., 0.));
        if (Inputs::isPressed(PAD_LEFT))
            transform.addRotation(vec3(0., -rs, 0.));
        if (Inputs::isPressed(PAD_RIGHT))
            transform.addRotation(vec3(0., rs, 0.));
    }

    if (enableRotation_mouse)
    {
        // Map the cursor position to the current rotation
        if (Inputs::isPressed(MOUSE_LEFT))
        {
            if (!mouseHeld)
            {
                mouseHeld = true;
                beginDragPos = Inputs::mousePos();
                beginDragRot = transform.rotation;
            }
            double w = 200.f, h = 200.f;
            auto mousePosition = Inputs::mousePos();
            auto offset = mousePosition - beginDragPos;
            quat rotWorld = quat(vec3(0.f, offset.x / w, 0.f));
            quat rotLocal = quat(vec3(offset.y / h, 0.f, 0.f));
            transform.setRotation(rotLocal * beginDragRot * rotWorld);
        }
        else
        {
            mouseHeld = false;
        }
    }

    if (enableMovement)
    {
        float ms = movementSpeed * getSpeedMultiplier() * Application::getDeltaTime();
        if (Inputs::isPressed(CHAR_UP)) // Z
            velocity += transform.getForwardVector() * ms;
        if (Inputs::isPressed(CHAR_DOWN)) // S
            velocity += transform.getForwardVector() * -ms;
        if (Inputs::isPressed(CHAR_LEFT))
            velocity += transform.getRightVector() * -ms;
        if (Inputs::isPressed(CHAR_RIGHT))
            velocity += transform.getRightVector() * ms;
        if (Inputs::isPressed(CHAR_BOTTOM))
            velocity += transform.getUpVector() * -ms;
        if (Inputs::isPressed(CHAR_TOP))
            velocity += transform.getUpVector() * ms;

        sprintSpeedMultiplier = Inputs::isPressed(LSHIFT) ? 2.25f : 1.0f;

        transform.addPosition(velocity * tweenSpeedMultiplier);
    }

}

void Controller::updateSpeedMultiplier()
{
    int sign = (int)isDirty ? 1 : -1;
    tweenSpeedMultiplier += sign * (Application::getDeltaTime() / speedSmoothing);
    tweenSpeedMultiplier = std::max(0.f, std::min(1.0f, tweenSpeedMultiplier));
    printf("Speed multiplier: %f | Is Dirty: %s\n", tweenSpeedMultiplier, isDirty ? "true" : "false");
    printf("Delta Time: %f | FPS: %f\n", Application::getDeltaTime(), 1.0f / Application::getDeltaTime());
}

float Controller::getSpeedMultiplier()
{
    return tweenSpeedMultiplier * sprintSpeedMultiplier;
}
