using UnityEngine;
using UnityEngine.SceneManagement;

public class NextSceneButtom : MonoBehaviour
{
    [SerializeField] private string nextSceneName = "SampleScene";

    public void LoadScene(string sceneName)
    {
        SceneManager.LoadScene(nextSceneName);
    }
}
