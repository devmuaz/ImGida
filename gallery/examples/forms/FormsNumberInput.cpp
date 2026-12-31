#include <ImGida/Forms.hpp>

bool FormsNumberInput() {
    static double zoom = 1.25;
    return ImGida::NumberInput("zoom", zoom, {.min = .5, .max = 4, .step = .25});
}
