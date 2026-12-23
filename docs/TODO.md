# Add ASAP:

- ```extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME)``` in the instances.

# AFTER SCF is done:
- Implement shader generator that instead of writing the same shader code for every object, generates a shader based on the description of the objects from the scf file checking through the nodes.
- Do the same for pipelines, instead of creating a pipeline for every object, create a pipeline based on the description of the objects, Also keep the pipelineIDs global and unique and save everyone in a separate file most likely in a JSON maybe.
- 