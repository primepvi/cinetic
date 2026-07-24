#ifndef CB_NODE_H
#define CB_NODE_H

#include <cb_engine/core/array_list.h>
#include <cb_engine/types.h>

#include <cb_runtime/components/collider.h>
#include <cb_runtime/components/script.h>
#include <cb_runtime/components/sprite.h>
#include <cb_runtime/components/transform.h>

typedef struct Node {
  CB_WEAK struct Node *parent;
  
  CB_OWNED char *name;
  CB_OWNED ArrayList *childrens;

  CB_OWNED Transform *transform;
  CB_OWNED Sprite *sprite;
  CB_OWNED Script *script;
  CB_OWNED Collider *collider;
} Node;

Node *node_new(Node *parent, const char *name);
void node_destroy(Node *node);

void node_set_transform(Node *node, Transform transform);
void node_set_sprite(Node *node, Sprite sprite);
void node_set_script(Node *node, Script script);
void node_set_collider(Node *node, Collider collider);

void node_push_children(Node *node, Node *children);
Node *node_find_child(Node *parent, const char *name);

#endif
