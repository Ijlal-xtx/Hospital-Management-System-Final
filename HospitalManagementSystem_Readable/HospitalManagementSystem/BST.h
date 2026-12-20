#pragma once
#include "Patient.h"
class PatientBSTNode
{
public:
    Patient *patient;
    PatientBSTNode *left;
    PatientBSTNode *right;
    PatientBSTNode(Patient *p)
    {
        left = right = nullptr;
        patient = p;
    }
};
// BST nodes reference patients already stored in PatientManager.
class PatientBST
{
private:
    PatientBSTNode *root;

public:
    PatientBST()
    {
        root = nullptr;
    }
    void insertPatient(Patient *patient)
    {
        root = insert(root, patient);
    }
    PatientBSTNode *insert(PatientBSTNode *root, Patient *patient)
    {
        if (root == nullptr)
        {
            return new PatientBSTNode(patient);
        }
        if (patient->id > root->patient->id)
        {
            root->right = insert(root->right, patient);
        }
        else if (patient->id < root->patient->id)
        {
            root->left = insert(root->left, patient);
        }
        return root;
    };
    Patient *searchPatient(int patientID)
    {
        return search(root, patientID);
    };
    Patient *search(PatientBSTNode *root, int patientID)
    {
        if (root == nullptr)
        {
            return nullptr;
        }
        if (root->patient->id == patientID)
        {
            return root->patient;
        }
        if (patientID > root->patient->id)
        {
            return search(root->right, patientID);
        }
        else if (patientID < root->patient->id)
        {
            return search(root->left, patientID);
        }
        return nullptr;
    };
    void removePatient(int patientID)
    {
        root = remove(root, patientID);
    }
    PatientBSTNode *remove(PatientBSTNode *root, int patientID)
    {
        if (root == nullptr)
        {
            return nullptr;
        }
        if (patientID > root->patient->id)
        {
            root->right = remove(root->right, patientID);
        }
        else if (patientID < root->patient->id)
        {
            root->left = remove(root->left, patientID);
        }
        else
        {
            if (root->left == nullptr && root->right == nullptr)
            {
                delete root;
                root = nullptr;
                return nullptr;
            }
            if (root->left == nullptr && root->right != nullptr)
            {
                PatientBSTNode *rightChild = root->right;
                delete root;
                return rightChild;
            }
            if (root->left != nullptr && root->right == nullptr)
            {
                PatientBSTNode *leftChild = root->left;
                delete root;
                return leftChild;
            }
            PatientBSTNode *temp = root->right;
            while (temp->left != nullptr)
            {
                temp = temp->left;
            }
            root->patient = temp->patient;
            root->right = remove(root->right, temp->patient->id);
        }
        return root;
    }
    void displayInOrder()
    {
        inOrder(root);
    }
    void displayPostOrder()
    {
        postOrder(root);
    }
    void displayPreOrder()
    {
        preOrder(root);
    }
    void inOrder(PatientBSTNode *node)
    {
        if (node == nullptr)
        {
            return;
        }
        inOrder(node->left);
        cout << node->patient->id << " ";
        inOrder(node->right);
    }
    void postOrder(PatientBSTNode *node)
    {
        if (node == nullptr)
        {
            return;
        }
        postOrder(node->left);
        postOrder(node->right);
        cout << node->patient->id << " ";
    }
    void preOrder(PatientBSTNode *node)
    {
        if (node == nullptr)
        {
            return;
        }
        cout << node->patient->id << " ";
        preOrder(node->left);
        preOrder(node->right);
    }
};
