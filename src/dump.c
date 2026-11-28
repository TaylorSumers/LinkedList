#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <direct.h>
#include <assert.h>
#include <string.h>

#include "list.h"

static size_t g_dump_counter = 0;
const size_t GRAPHVIZ_BUFFER_LEN = 8192;
const size_t HTML_BUFFER_LEN = 16384;

static void GetTimestamp(char* timestamp, size_t timestamp_size){
    time_t now = time(NULL);
    const struct tm* local_time = localtime(&now);
    strftime(timestamp, timestamp_size, "%Y-%m-%d_%H-%M-%S", local_time);
}

static int CreateDumpDir(char* dump_dir, size_t dump_dir_size){
    char timestamp[32];
    GetTimestamp(timestamp, sizeof(timestamp));
    snprintf(dump_dir, dump_dir_size, "dumps/%s", timestamp);
    if (_mkdir(dump_dir)){
        perror(dump_dir);
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}


static void CreateGraphvizCmd(const List* list, char* graphviz_cmd){
    snprintf(graphviz_cmd, GRAPHVIZ_BUFFER_LEN,
             "digraph List {\nrankdir=LR;\nnode [shape=record];\n");

    for (size_t i = 0; i <= list->capacity; i++){
        const Node* node = &list->buffer[i];
        if(node->value != POISON || i == 0){
            size_t length = strlen(graphviz_cmd);
            snprintf(graphviz_cmd + length, GRAPHVIZ_BUFFER_LEN - length,
                    "n%zu [label=\"value = %d|prev = %zu|next = %zu\"];\n",
                    i, node->value, node->prev, node->next);

            if (node->next <= list->capacity){
                length = strlen(graphviz_cmd);
                snprintf(graphviz_cmd + length, GRAPHVIZ_BUFFER_LEN - length,
                        "n%zu -> n%zu%s;\n", i, node->next,
                        node->next == 0 ? " [constraint=false]" : "");
            }
        }
    }

    size_t length = strlen(graphviz_cmd);
    snprintf(graphviz_cmd + length, GRAPHVIZ_BUFFER_LEN - length, "}\n");
}

static int CreateGraph(char* graphviz_cmd, char* dump_dir){
    char dot_path[128];
    char svg_path[128];

    snprintf(dot_path, sizeof(dot_path), "%s/graph_%zu.dot", dump_dir, g_dump_counter);
    snprintf(svg_path, sizeof(svg_path), "%s/graph_%zu.svg", dump_dir, g_dump_counter);

    FILE* dot_file = fopen(dot_path, "w");
    if (dot_file == NULL){
        perror(dot_path);
        return EXIT_FAILURE;
    }
    fputs(graphviz_cmd, dot_file);
    fclose(dot_file);

    char command[1024];
    snprintf(command, sizeof(command), "dot -Tsvg \"%s\" -o \"%s\"", dot_path, svg_path);
    if (system(command) != 0){
        fprintf(stderr, "Graphviz failed\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

static void HtmlAddDocHeader(char* html_content, size_t html_content_size){
        char timestamp[32];
        GetTimestamp(timestamp, sizeof(timestamp));
        snprintf(html_content, html_content_size, "<pre>%s</pre>", timestamp);
}


static void HtmlAddTableHeader(const char* file, const char* func, char* html_content, size_t html_content_size){
    snprintf(html_content, html_content_size, 
            "<pre>%s:%s:\n"
            "%-20s %-8s %-14s %-22s %-22s\n", file, func, "address", "index", "value", "prev", "next");
}

static void HtmlAddTableContent(char* html_content, size_t html_content_size, const List* list){
    for (size_t i = 0; i <= list->capacity; i++){
        const Node* node = &list->buffer[i];
        size_t length = strlen(html_content);
        snprintf(html_content + length, html_content_size - length,
            "%-20p %-8zu %-14d %-22zu %-22zu\n",
            (void*)node, i, node->value, node->prev, node->next);
    }
}

static void HtmlAddGraph(char* html_content, size_t html_content_size){
    snprintf(html_content, html_content_size,
            "</pre>\n"
            "<img src=\"graph_%zu.svg\" width=\"600\" height=\"400\">\n\n",
            g_dump_counter);
}

static void CreateHtmlContent(const List* list, const char* file, const char* func, char* html_content){
    if (g_dump_counter == 0){
        HtmlAddDocHeader(html_content, HTML_BUFFER_LEN);
    }

    size_t html_lenght = strlen(html_content);
    HtmlAddTableHeader(file, func, html_content + html_lenght, HTML_BUFFER_LEN - html_lenght);
    
    html_lenght = strlen(html_content);
    HtmlAddTableContent(html_content + html_lenght, HTML_BUFFER_LEN - html_lenght, list);

    html_lenght = strlen(html_content);
    HtmlAddGraph(html_content + html_lenght, HTML_BUFFER_LEN - html_lenght);
}


static int AppendToHtml(char* html_content, char* dump_dir){
    char html_path[128];
    snprintf(html_path, sizeof(html_path), "%s/index.html", dump_dir);

    FILE* html_file = fopen(html_path, "a");
    if (html_file == NULL){
        perror(html_path);
        return EXIT_FAILURE;
    }
    fputs(html_content, html_file);
    fclose(html_file);

    return EXIT_SUCCESS;
}


void ListDump(const List* list, const char* file, const char* func){
    assert(list);
    assert(file);
    assert(func);
    static char dump_dir[64];

    if(g_dump_counter == 0){
        if (_mkdir("dumps") == -1 && errno != EEXIST){
            perror("dumps");
            return;
        }
        if(CreateDumpDir(dump_dir, sizeof(dump_dir)) == EXIT_FAILURE){
            return;
        }
    }


    char graphviz_cmd[GRAPHVIZ_BUFFER_LEN];
    CreateGraphvizCmd(list, graphviz_cmd);
    if(CreateGraph(graphviz_cmd, dump_dir) == EXIT_FAILURE){
        return;
    }

    char html_content[HTML_BUFFER_LEN];
    html_content[0] = '\0';
    CreateHtmlContent(list, file, func, html_content);
    if(AppendToHtml(html_content, dump_dir) == EXIT_FAILURE){
        return;
    }

    g_dump_counter++;
}