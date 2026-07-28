using UnityEngine;
using UnityEngine.SceneManagement;

public class Lake : MonoBehaviour
{
    [SerializeField]
    string gameOverSceneName = "GameOverScene";

    private void OnTriggerEnter(Collider other)
    {
        // ƒvƒŒƒCƒ„[‚ª…‚ÉG‚ê‚½‚ç
        if (other.CompareTag("Player"))
        {
            SceneManager.LoadScene(gameOverSceneName);
        }
    }
}
