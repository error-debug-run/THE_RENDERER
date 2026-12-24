# 22/12/2026
## Found out:
- (*FIXED* *<ins>not implemented for all classes</ins>*) I was using a generate ID function that was generating ID for the classes whereas I could just use constructors with increment statements that would end up as an incrementing ID.

- For the pipelineID in sceneObjects to make sense I would have to have made the pipeline for that or same kind of object beforehand in order to use its ID as pipelineID in the sceneObject. (Got to know this while writing the loop to draw the scene in DrawFrame in Renderer.cpp).\
 \
**Fix**: Ensure that pipelines are created before creating scene objects that reference them. Which brings us to another point where we have to add another function called the @ObjectResolver which will check the object info and build a pipeline according to it. And this time rather than local IDs we need to implement global IDs which ensures a single pipeline can be used for multiple objects which share the same charecteristics.

- (*FIXED*)Swapchain's ImageView is not the same as the ImageView returned by ``` VkCreateImageView ``` and even if the imageViews created at the swapchain can be used for colorAttachments it can't be used for the depthAttachments.

- To use Transform as \
```VkPushConstants(commandBuffer, p->layout, VK_SHADER_STAGE_VERTEX_BIT, 0, sizeof(glm::mat4), &obj.so_transform);```\
the layout on the current pipeline on which we are implementing the Transform must have included ```VkPushConstantRange``` in it's ```VkPipelineLayoutCreateInfo```.


## C++ manner discovery:
If a class in C++ is being copied to another class variable or to ay function and if one of it's underlying elements is move-only, the compiler throws an error, because it tries to copy the move-only variable along with the other class element and to avoid the error we have to make the whole class move-onle(one of the solutions). And move it as:\
> ``` newClass = std::move(class); ```




# 23/12/2026
## Found out:
- For every functionality/charecteristics(depth, stencils, etc.) added to the images/objects each of them should be then referred to the Pipelines of those images/objects or those won't be implemented while rendering the images/objects.

# 24/12/2026
## Found out:
- Instead of having a loop based on sceneobjects and looping them through their pipelines, it's better to make the loops based on the pipelines and loop them through the pipeline's objects resulting that to only binding the descripto sets once per pipeline binding than doing it multiple times for every changes obj->pipeline for each scene.
- Vulkan doesn't use glm scales as pixels it's bound and scaled inside: \
```X: [-1, 1], Y: [-1, 1], Z: [0, 1]```
## Milestones:
- (**COMPLETED**) Successfully generated and rendered my first procedurally generated sphere using the custom SphereGenerator, without relying on external modelling software.
- Successfully rendered multiple spheres with different radii and per-vertex colours within the same scene.
- Increased sphere tessellation to 30 segments and 30 rings to achieve smoother geometry.