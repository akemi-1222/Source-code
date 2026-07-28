using UnityEngine;
using UnityEngine.SceneManagement;

public class Tent : MonoBehaviour
{
    [SerializeField]
    string gameOverSceneName = "ClearScene";

    private void OnTriggerEnter(Collider other)
    {
        // ƒvƒŒƒCƒ„[‚ª…‚ÉG‚ê‚½‚ç
        if (other.CompareTag("Player"))
        {
            SceneManager.LoadScene(gameOverSceneName);
        }
    }
}
