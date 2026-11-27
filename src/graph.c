#include <Python.h>
#include "graph.h"

int graph(const char* filename) {
    Py_Initialize();
    PyRun_SimpleString("import sys; sys.path.insert(0, 'graphing')");

    PyObject *module = PyImport_ImportModule("graph");
    if (!module) {
        PyErr_Print(); 
        Py_Finalize(); 
        return -1;
    }

    PyObject *func = PyObject_GetAttrString(module, "graph");
    if (!func || !PyCallable_Check(func)) {
        PyErr_Print();
        Py_XDECREF(func); Py_DECREF(module); Py_Finalize();
        return -1;
    }

    PyObject *result = PyObject_CallFunction(func, "s", filename);
    int ok = (result != NULL);
    if (!ok) PyErr_Print();

    Py_XDECREF(result);
    Py_DECREF(func);
    Py_DECREF(module);
    Py_Finalize();
    return ok ? 0 : -1;
}