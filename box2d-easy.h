b2ShapeDef staticShapeDef;
b2ShapeDef dynamicShapeDef;

void box2d_easy_init(void) {
    staticShapeDef = b2DefaultShapeDef();
    staticShapeDef.density     = 1.0f;
    staticShapeDef.friction    = 0.3f;
    staticShapeDef.restitution = 0.6f;

    dynamicShapeDef = b2DefaultShapeDef();
    dynamicShapeDef.density     = 1.0f;
    dynamicShapeDef.friction    = 0.2f;
    dynamicShapeDef.restitution = 0.9f;
}

void box2d_easy_circle(b2WorldId world, b2Vec2 center, float radius) {
    b2BodyDef bodyDef = b2DefaultBodyDef();
    bodyDef.type     = b2_staticBody;
    bodyDef.position = center;
    b2BodyId body = b2CreateBody(world, &bodyDef);

    b2Circle circle;
    circle.center = center;
    circle.radius = radius;

    b2CreateCircleShape(body, &staticShapeDef, &circle);
}


void box2d_easy_ball(b2WorldId world, b2Vec2 center, float radius) {
    b2BodyDef bodyDef = b2DefaultBodyDef();
    bodyDef.type           = b2_dynamicBody;
    bodyDef.position       = center;
    bodyDef.linearDamping  = 0.0f;
    bodyDef.angularDamping = 0.0f;
    b2BodyId body = b2CreateBody(world, &bodyDef);

    b2Circle circle;
    circle.center = center;
    circle.radius = radius;

    b2CreateCircleShape(body, &dynamicShapeDef, &circle);
}


void box2d_easy_rect(b2WorldId world, Rectangle rect) {
    b2Vec2 center = {
        rect.x + rect.width  * 0.5f,
        rect.y + rect.height * 0.5f
    };

    b2BodyDef bodyDef = b2DefaultBodyDef();
    bodyDef.type     = b2_staticBody;
    bodyDef.position = center;
    b2BodyId body = b2CreateBody(world, &bodyDef);

    b2Polygon box = b2MakeBox(
        rect.width  * 0.5f,
        rect.height * 0.5f
    );

    b2CreatePolygonShape(body, &staticShapeDef, &box);
}

void box2d_easy_tri(b2WorldId world, b2Vec2 center, float a) {
    float h = a * 0.866025403784f;

    b2Vec2 vertices[3] = {
        { -a * 0.5f, -h / 3.0f },   // bottom left
        {  a * 0.5f, -h / 3.0f },   // bottom right
        {  0.0f, 2.0f * h / 3.0f }, // top
    };
    b2Hull hull = b2ComputeHull(vertices, 3);

    b2BodyDef bodyDef = b2DefaultBodyDef();
    bodyDef.type     = b2_staticBody;
    bodyDef.position = center;
    b2BodyId body = b2CreateBody(world, &bodyDef);

    b2Polygon triangle = b2MakePolygon(&hull, 3);

    b2CreatePolygonShape(body, &staticShapeDef, &triangle);
}

void box2d_easy_capsule(b2WorldId world, b2Vec2 position, b2Capsule capsule) {
    b2BodyDef bodyDef = b2DefaultBodyDef();
    bodyDef.type     = b2_staticBody;
    bodyDef.position = position;
    b2BodyId body = b2CreateBody(world, &bodyDef);

    b2CreateCapsuleShape(body, &staticShapeDef, &capsule);
}
