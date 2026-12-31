#include <ImGida/Feedback.hpp>
#include <ImGida/Layout.hpp>

void FeedbackSkeleton() {
    using namespace ImGida;
    Row({.gap = 12}, [] {
        Skeleton("avatar", {44, 44}, {.radius = 22});
        Stack([] {
            Skeleton("name", {136, 16});
            Skeleton("address", {220, 16});
        });
    });
}
