#include <ImGida/Field.hpp>
#include <ImGida/RadioGroup.hpp>

void FieldChoiceCard() {
    using namespace ImGida;
    static int environment = 1;
    Field(
        "compute", "Compute Environment",
        [] {
            constexpr Option environments[] = {
                {.id = "k8s", .label = "Kubernetes", .description = "Run GPU workloads on a K8s cluster."},
                {.id = "vm",
                 .label = "Virtual Machine",
                 .description = "Access a cluster to run GPU workloads."},
            };
            (void)RadioCards("environment", environments, environment);
        },
        {.description = "Select the compute environment for your cluster.", .descriptionAbove = true}
    );
}
