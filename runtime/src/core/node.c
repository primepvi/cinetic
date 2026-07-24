#include <cb_runtime/core/runtime.h>
#include <cb_runtime/core/node.h>

#include <stdlib.h>
#include <string.h>

Node *node_new(Node *parent, const char *name) {
  Node *node = calloc(1, sizeof(Node));
  node->parent = parent;
  node->name = strdup(name);
  node->childrens = array_list_new_ptr(32);

  return node;
}

void node_destroy(Node *node) {
  for (u32 i = 0; i < array_list_length(node->childrens); i++) {
    Node *current = array_list_at(node->childrens, i);
    node_destroy(current);
  }

  free(node->name);
  array_list_destroy(node->childrens);

  if (node->transform != NULL)
    free(node->transform);
  if (node->sprite != NULL)
    free(node->sprite);
  if (node->collider != NULL)
    free(node->collider);
  if (node->script != NULL)
    script_destroy(node->script, runtime_get_luavm());

  free(node);
}

void node_set_transform(Node *node, Transform transform) {
  if (node->transform == NULL) {
    node->transform = malloc(sizeof(Transform));
  }

  *node->transform = transform;
}

void node_set_sprite(Node *node, Sprite sprite) {
  if (node->sprite == NULL) {
    node->sprite = malloc(sizeof(Sprite));
  }

  *node->sprite = sprite;
}

void node_set_script(Node *node, Script script) {
  if (node->script == NULL) {
    node->script = malloc(sizeof(Script));
  }

  *node->script = script;
}

void node_set_collider(Node *node, Collider collider) {
  if (node->collider == NULL) {
    node->collider = malloc(sizeof(Collider));
  }

  *node->collider = collider;
}

void node_push_children(Node *node, Node *children) {
  array_list_push_ptr(node->childrens, children);
}

Node *node_find_child(Node *parent, const char *name) {
  Node *result = NULL;
  
  for (u32 i = 0; array_list_length(parent->childrens); i++) {

    Node *current = array_list_at(parent->childrens, i);
    if (current == NULL)
      continue;

    if (strcmp(current->name, name) == 0) {
      result = current;
      break;
    }

    Node *current_child = node_find_child(current, name);
    if (current_child != NULL && strcmp(current_child->name, name) == 0) {
      result = current_child;
      break;
    }
  }

  return result;
}
