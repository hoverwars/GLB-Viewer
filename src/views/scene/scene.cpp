#include <format>
#include <string>
#include <cmath>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <imgui/imgui.h>
#include <imgui/IconsLucide.h>
#include <stack>

#include "scene.h"
#include "../../utils/darkStyle.h"
#include "../../utils/logs.h"
#include "../../utils/imgui_utils.h"
#include "../../controllers/windowContextProvider.h"
#include "../../controllers/nodeHandler.h"

using namespace std;

Scene::Scene()
{
    logInfo("Starting scene setup...");
    _shader = new Shader(
        "resource/shaders/default_vertex_shader.vert", 
        "resource/shaders/default_fragment_shader.frag"
    );
    _framebuffer = new Framebuffer();
    _renderer = [this]() { this->renderContent(); };
    _camera = new Camera();
    _keyListener = new PriorityKeyPressedListener(vector<int>{GLFW_KEY_X, GLFW_KEY_Y, GLFW_KEY_W});

    glLineWidth(3);
    glGenVertexArrays(1, &_vao);
    glGenBuffers(1, &_vbo);
    glGenBuffers(1, &_ebo);
    glEnable(GL_DEPTH_TEST);

    _grid = vector<glm::vec3>();
    for (float i = -100; i <= 100; i += 1)
    {
        _grid.push_back(glm::vec3(-100.0f, (float)i, 0.0f));
        _grid.push_back(glm::vec3(100.0f, (float)i, 0.0f));

        _grid.push_back(glm::vec3((float)i, -100.0f, 0.0f));
        _grid.push_back(glm::vec3((float)i, 100.0f, 0.0f));
    }

    _subGrid = vector<glm::vec3>();
    for (float i = -10; i <= 10; i += 1)
    {
        _subGrid.push_back(glm::vec3(-100.0f, (float)i*10, 0.0f));
        _subGrid.push_back(glm::vec3(100.0f, (float)i*10, 0.0f));

        _subGrid.push_back(glm::vec3((float)i*10, -100.0f, 0.0f));
        _subGrid.push_back(glm::vec3((float)i*10, 100.0f, 0.0f));
    }

    logInfo("Buffers ready.");
}

Scene::~Scene()
{
    delete _shader;
    delete _framebuffer;
    delete _camera;
    delete _keyListener;
}

void Scene::handleTransformations()
{   
    // Not in transformation mode, or no node to transform
    if (_mouseMode == 0 || NodeHandler::getInstance()->getParentNodes().size() == 0) return;
    
    // Set the bool to toogle transformation mode
    if (ImGui::IsWindowHovered() && ImGui::IsMouseClicked(ImGuiMouseButton_Left))
    {
        _isTransforming = true;
    }
    if (_isTransforming && !ImGui::IsMouseDown(ImGuiMouseButton_Left))
    {
        _isTransforming = false;
    }

    // Not applying transformation
    if (!_isTransforming) return;

    //ImGui::mouse
    // int transformationRestriction = _keyListener->lastPressed();
    /*ImVec2 delta = ImVec2(
        ImGui::GetIO().MousePos.x - ImGui::GetCursorScreenPos().x,
        ImGui::GetIO().MousePos.y - ImGui::GetCursorScreenPos().y
    );*/

    // If cursor is now outside of the scene window.
    // if (delta.x < 0 || delta.y < 0 || delta.x > region.x || delta.y > region.y)

    //cout << delta.x << " " << delta.y << endl;

    // Look for the top node only selected.

    // TODO: Use an event driven code to propagate event through the application.
    vector<Node*> topLevelSelectedNodes = {};
    stack<Node*> toVisit;
    for (Node* parent : NodeHandler::getInstance()->getParentNodes())
    {
        toVisit.push(parent);
    }

    while (toVisit.size() > 0)
    {
        Node* current = toVisit.top();
        toVisit.pop();

        if (current->isSelected())
        {
            topLevelSelectedNodes.push_back(current);
        }
        else if (current->hasChild())
        {
            for (Node* child : current->getChildren())
            {
                toVisit.push(child);
            }
        }
    }

    switch (_mouseMode)
    {
        case SCALE:
            const ImVec2 sceneRegion = ImGui::GetContentRegionAvail();
            const ImVec2 sceneCenter = ImVec2(sceneRegion.x / 2, sceneRegion.y / 2);

            const ImVec2 prevMousePosRelative = ImVec2(
                ImGui::GetIO().MousePosPrev.x - ImGui::GetCursorScreenPos().x,
                ImGui::GetIO().MousePosPrev.y - ImGui::GetCursorScreenPos().y
            );

            const ImVec2 mousePosRelative = ImVec2(
                ImGui::GetIO().MousePos.x - ImGui::GetCursorScreenPos().x,
                ImGui::GetIO().MousePos.y - ImGui::GetCursorScreenPos().y
            );
            
            float deltaToCenter = distance(mousePosRelative, sceneCenter) - distance(prevMousePosRelative, sceneCenter);
            deltaToCenter *= 0.0001;
            if (deltaToCenter == 0) 
            {
                break;
            }
            
            for (Node* transforming : topLevelSelectedNodes)
            {
                transforming->scale(deltaToCenter);
            }

            break;
    }
}

void Scene::render(Region2D scenePos)
{
    Size2D fbSize = WindowContextProvider::getInstance()->getFramebufferSize();

    int windowHeight = fbSize.height - 30;
    
    ImGui::SetNextWindowPos(ImVec2(scenePos.x, 25));
    ImGui::SetNextWindowSize(ImVec2(scenePos.width, windowHeight));

    if (ImGui::Begin(ICON_LC_BOXES " Scene", NULL, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize))
    {
        renderMenu();
        
        ImVec2 spaceAvailablePos = ImGui::GetCursorScreenPos();
        ImVec2 spaceAvailable = ImGui::GetContentRegionAvail();
        
        _framebuffer->renderToFramebuffer(
            spaceAvailable.x,
            spaceAvailable.y,
            _renderer
        );
    
        ImGui::GetWindowDrawList()->AddImage(
            _framebuffer->getTextureId(), 
            spaceAvailablePos, 
            ImVec2(spaceAvailablePos.x + spaceAvailable.x, spaceAvailablePos.y + spaceAvailable.y), 
            ImVec2(0, 1), 
            ImVec2(1, 0)
        );
    
        _camera->setSceneHovered(ImGui::IsWindowHovered());
        handleTransformations();
    
        ImGui::End();
    }
}

void Scene::renderContent()
{
    glClearColor(tertiaryBgColor.x, tertiaryBgColor.y, tertiaryBgColor.z, tertiaryBgColor.w);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    _shader->use();

    // MVP
    glm::mat4 model = glm::mat4(1.0f);
    glUniformMatrix4fv(_shader->getUniformLocation("model"), 1, GL_FALSE, glm::value_ptr(model));
    
    // Camera (new)
    ImVec2 spaceAvailable = ImGui::GetContentRegionAvail();
    glm::mat4 view = _camera->updateCamera(spaceAvailable.y);

    glUniformMatrix4fv(_shader->getUniformLocation("view"), 1, GL_FALSE, glm::value_ptr(view));

    glm::mat4 projection;
    // projection = glm::ortho(0.0f, 800.0f, 0.0f, 600.0f, 0.1f, 100.0f);
    projection = glm::perspective(glm::radians(_camera->K_FOV_DEGREES), spaceAvailable.x / spaceAvailable.y, 0.1f, 1000.0f);
    glUniformMatrix4fv(_shader->getUniformLocation("projection"), 1, GL_FALSE, glm::value_ptr(projection));

    if (_showGrid)
        renderGrid();

    for (Node* node: NodeHandler::getInstance()->getParentNodes())
    {
        renderNode(node);
    }
}

void Scene::renderGrid()
{
    // Draw grid
    glLineWidth(1);
    glBindVertexArray(_vao);
    glBindBuffer(GL_ARRAY_BUFFER, _vbo);
    glBufferData(GL_ARRAY_BUFFER, _grid.size() * sizeof(glm::vec3), _grid.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);

    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    glUniform4f(_shader->getUniformLocation("inputColor"), shaderLineColor.x, shaderLineColor.y, shaderLineColor.z, 1.0f);
    glDrawArrays(GL_LINES, 0, _grid.size());
    glBindVertexArray(0);

    // Draw subgrid 
    glLineWidth(3);
    glBindVertexArray(_vao);
    glBindBuffer(GL_ARRAY_BUFFER, _vbo);
    glBufferData(GL_ARRAY_BUFFER, _subGrid.size() * sizeof(glm::vec3), _subGrid.data(), GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);

    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    glUniform4f(_shader->getUniformLocation("inputColor"), shaderLineColor.x, shaderLineColor.y, shaderLineColor.z, 1.0f);
    glDrawArrays(GL_LINES, 0, _subGrid.size());
    glBindVertexArray(0);

    // Reset line width
    glLineWidth(1);
}

void Scene::renderNode(Node* node)
{   
    // Early return if this node should not be displayed 
    // (a node not visible with children doesnt) display its children
    if (!node->isVisible()) return;

    // If this node has children, display them.
    if (node->hasChild())
    {
        for (Node* child : node->getChildren())
        {
            renderNode(child);
        }
    }

    // If this node has a mesh, display this node.
    Mesh* mesh = node->getMesh();
    if (mesh != nullptr)
    {
        // GLTF is Y-up but the application is Z up. Apply a rotation to transform the model to be z-up 
        glm::mat4 model = node->applyTransformations(glm::rotate(glm::mat4(1.0f), glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f)));
        glUniformMatrix4fv(_shader->getUniformLocation("model"), 1, GL_FALSE, glm::value_ptr(model));

        for (MeshPart* part : mesh->getParts())
        {
            vector<glm::vec3> vertices = part->getVertices()->getData();
            vector<unsigned short> indices = part->getIndices()->getData();

            // Bind our buffers
            glBindVertexArray(_vao);
            glBindBuffer(GL_ARRAY_BUFFER, _vbo);
            glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(glm::vec3), vertices.data(), GL_STATIC_DRAW);
            
            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _ebo);
            glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(short), indices.data(), GL_STATIC_DRAW); 
            
            // Specifying to OpenGL how to interpret our vertices
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
            glEnableVertexAttribArray(0);  
                        
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

            Material* material = part->getMaterial();
            glUniform4f(
                _shader->getUniformLocation("inputColor"), 
                material == nullptr ? shaderFillColor.x : material->getPbrBaseColor().x, 
                material == nullptr ? shaderFillColor.y : material->getPbrBaseColor().y, 
                material == nullptr ? shaderFillColor.z : material->getPbrBaseColor().z,
                material == nullptr ? 1.0f : material->getPbrBaseColor().w
            );

            glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_SHORT, 0);
            
            if (_displayLines)
            {
                glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
                ImVec4 lineColor = node->isSelected() ? shaderSelectedLineColor : shaderLineColor;
                glUniform4f(_shader->getUniformLocation("inputColor"), lineColor.x, lineColor.y, lineColor.z, 1.0f);
                glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_SHORT, 0);
            }

            glBindVertexArray(0);
        }
    }
}

bool displayButton(string icon, bool selected, bool applySameLineAttribute = true)
{
    if (selected)
    {
        ImGui::PushStyleColor(ImGuiCol_Text, primaryColor);
    }

    if (applySameLineAttribute)
        ImGui::SameLine();
    
    bool clicked = ImGui::Button(icon.c_str());

    if (selected)
    {
        ImGui::PopStyleColor(1);
    }

    return clicked;
}

void Scene::renderMenu()
{
    ImGui::PushFont(NULL, ImGui::GetStyle().FontSizeBase * 2);

    bool wasTargetingCenter = _camera->isTargetingCenter(); // Pop style after.
    if (wasTargetingCenter)
        ImGui::PushStyleColor(ImGuiCol_Text, primaryColor);

    if (ImGui::Button(ICON_LC_MAP_PINNED))
    {
        _camera->resetPosition();
    }

    if (wasTargetingCenter)
        ImGui::PopStyleColor(1);

    ImGui::SameLine();
    bool oldShowGrid = _showGrid; // To pop style.
    if (oldShowGrid)
        ImGui::PushStyleColor(ImGuiCol_Text, primaryColor);

    if (ImGui::Button(ICON_LC_GRID_3_X_3))
    {
        _showGrid = !_showGrid;
    }

    if (oldShowGrid)
        ImGui::PopStyleColor(1);

    bool oldDisplayLine = _displayLines; // To pop after
    if (oldDisplayLine)
        ImGui::PushStyleColor(ImGuiCol_Text, primaryColor);

    ImGui::SameLine();
    if (ImGui::Button(ICON_LC_SPLINE))
    {
        _displayLines = !_displayLines;
    }

    if (oldDisplayLine)
        ImGui::PopStyleColor(1);

    ImGui::SameLine(0, 50);

    if (displayButton(ICON_LC_MOUSE_POINTER, _mouseMode == FREE_MOUSE, false))
        _mouseMode = FREE_MOUSE;

    if (displayButton(ICON_LC_MOVE_3D, _mouseMode == TRANSLATE))
        _mouseMode = TRANSLATE;

    if (displayButton(ICON_LC_SCALING, _mouseMode == SCALE))
        _mouseMode = SCALE;

    if (displayButton(ICON_LC_ROTATE_3D, _mouseMode == ROTATE))
        _mouseMode = ROTATE;

    ImGui::PopFont();
}