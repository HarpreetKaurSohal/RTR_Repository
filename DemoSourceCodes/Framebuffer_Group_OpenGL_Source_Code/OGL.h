
#pragma once

#define MYICON 101



class FBOEffect
{
public:
    GLuint width;
    GLuint height;
    GLuint fbo;
    GLuint rbo;

    FBOEffect();

    virtual ~FBOEffect();

    virtual void draw(void) = 0;
};





class RenderSceneClass : public FBOEffect
{
public:
    mat4  perspectiveProjectionMatrix;

    int timer;

    RenderSceneClass();


    ~RenderSceneClass();


    void resize(void);


    void draw(void);


    void update(void);

};





class MasterScreenClass
{
public:
    GLuint shaderProgramObject;
    GLuint vao;
    GLuint vbo_position;
    GLuint vbo_texcoord;

    GLuint uModelMatrixUniform;
    GLuint uViewMatrixUniform;
    GLuint uProjectionMatrixUniform;
    GLuint uTextureSamplerUniform;
    GLuint uRadiusUniform;
    GLuint uSoftnessUniform;

    GLuint FBOTexture;

    float vignetteRadius;
    float vignetteSoftness;

    int fadeFlag;
    int sceneNumber;
    int timer;


    MasterScreenClass();


    ~MasterScreenClass();


    void initialize(void);


    void update(void);


    void draw(void);

};





class TextureScreenClass
{
public:
    GLuint shaderProgramObject;
    GLuint vao;
    GLuint vbo_position;
    GLuint vbo_texcoord;

    GLuint uModelMatrixUniform;
    GLuint uViewMatrixUniform;
    GLuint uProjectionMatrixUniform;
    GLuint uTextureSamplerUniform;
    GLuint uRadiusUniform;
    GLuint uSoftnessUniform;

    GLuint logoTexture;
    GLuint titleTexture;
    GLuint member_1_Texture;
    GLuint member_2_Texture;
    GLuint glTexture;
    GLuint musicTexture;
    GLuint referenceTexture;
    GLuint specialThanksTexture;
    GLuint valuableGuidanceTexture;
    GLuint ignitedByTexture;
    GLuint thankYouTexture;

    float vignetteRadius;
    float vignetteSoftness;

    int fadeFlag;
    int textureIndex;
    int timer;



    TextureScreenClass();


    ~TextureScreenClass();


    void initialize(void);


    void update(void);


    void draw(void);

};

